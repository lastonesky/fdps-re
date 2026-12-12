#!/usr/bin/env python3
"""FDPS native trace host -- execute the ORIGINAL x86 bytes under Unicorn.

This is a lightweight in-process "DOS host" for the reconstructed 32-bit
linear memory image (analysis/seg_*.bin, dumped from DOS4GW after load).
It does NOT need DOSBox-X or a decompiler: it runs the real CPU instructions
and records exactly what the original code executes -- calls, register
writes, memory accesses.

Why not run FDPS.EXE directly?  FDPS.EXE is a DOS4GW LE protected-mode
executable; its MZ header is only a stub.  Loading it needs a full DPMI
host.  But analysis/seg_*.bin IS the already-loaded flat 32-bit image, so
any function can be executed directly at its original linear address.

Usage:
  fdps_trace_host.py <start_hex> [options]

  start_hex      linear address to begin execution (e.g. 569CE)
  --until HEX    stop address (default: function ret / 100000 insns)
  --maxins N     instruction budget (default 100000)
  --break HEX    breakpoint address (repeatable); stop and dump registers
  --reg NAME=HEX initial register (repeatable, e.g. --reg ESI=40014017)
  --push HEX     push a 32-bit stack arg before running (repeatable, in
                 reverse of C arg order -- i.e. last C arg first)
  --stack HEX    stack pointer to use (default 0x90000)
  --trace        print every instruction (default: only calls + breakpoints)
  --memdump HEX:LEN dump LEN bytes at linear addr when stopping
  --watch HEX    watch a 32-bit linear address, log on change
  --load FILE@ADDR   load a raw binary file at a linear address (repeatable)
  --memwrite ADDR=HEXBYTES  write raw bytes at linear addr (repeatable),
                 e.g. --memwrite 9001c=0400 --memwrite 9001e=0200

Examples:
  # trace the tiled RLE decoder with a fake caller stack frame:
  fdps_trace_host.py 569CE --reg EBP=90000 --push 20004 --maxins 5000 --trace

  # stop at the RLE helper call and inspect registers:
  fdps_trace_host.py 569CE --break 56B09 --reg EBP=90000

Requires: pip install unicorn capstone
"""
import argparse, os, struct, sys
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE, UcError
from unicorn.x86_const import *
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SEGDIR = os.path.join(ROOT, 'analysis')

REGS = {
    'EAX': UC_X86_REG_EAX, 'EBX': UC_X86_REG_EBX, 'ECX': UC_X86_REG_ECX,
    'EDX': UC_X86_REG_EDX, 'ESI': UC_X86_REG_ESI, 'EDI': UC_X86_REG_EDI,
    'EBP': UC_X86_REG_EBP, 'ESP': UC_X86_REG_ESP,
}

def load_segments(uc):
    loaded = []
    for fn in sorted(os.listdir(SEGDIR)):
        if not (fn.startswith('seg_') and fn.endswith('.bin')):
            continue
        base = int(fn[4:10], 16)
        data = open(os.path.join(SEGDIR, fn), 'rb').read()
        # map a 64K-aligned page covering the segment
        page = base & ~0xFFFF
        off = base - page
        span = (off + len(data) + 0xFFFF) & ~0xFFFF
        try:
            uc.mem_map(page, max(span, 0x10000))
        except UcError:
            pass
        uc.mem_write(base, data)
        loaded.append((base, len(data)))
    return loaded

def fmt_reg(uc):
    parts = []
    for n, r in REGS.items():
        parts.append(f'{n}={uc.reg_read(r):08x}')
    return ' '.join(parts)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('start', help='linear start address in hex')
    ap.add_argument('--until', default=None)
    ap.add_argument('--maxins', type=int, default=100000)
    ap.add_argument('--break', dest='breaks', action='append', default=[])
    ap.add_argument('--reg', action='append', default=[])
    ap.add_argument('--push', action='append', default=[])
    ap.add_argument('--stack', default='90000')
    ap.add_argument('--trace', action='store_true')
    ap.add_argument('--memdump', default=None)
    ap.add_argument('--watch', default=None)
    ap.add_argument('--memwrite', action='append', default=[])
    ap.add_argument('--load', action='append', default=[])
    a = ap.parse_args()

    start = int(a.start, 16)
    until = int(a.until, 16) if a.until else None
    breaks = {int(x, 16) for x in a.breaks}
    stack = int(a.stack, 16)

    uc = Uc(UC_ARCH_X86, UC_MODE_32)
    loaded = load_segments(uc)
    # extra scratch/stack region
    try:
        uc.mem_map(0x80000, 0x20000)
    except UcError:
        pass

    for ld in a.load:
        path, addr = ld.rsplit('@', 1)
        blob = open(path, 'rb').read()
        base = int(addr, 16)
        page = base & ~0xFFFF
        span = ((base - page) + len(blob) + 0xFFFF) & ~0xFFFF
        try: uc.mem_map(page, max(span, 0x10000))
        except UcError: pass
        uc.mem_write(base, blob)
        print(f'LOADED {path} @ {base:05X} ({len(blob)} bytes)')
    for mw in a.memwrite:
        addr, hexb = mw.split('=', 1)
        uc.mem_write(int(addr, 16), bytes.fromhex(hexb))
    for r in a.reg:
        name, val = r.split('=', 1)
        uc.reg_write(REGS[name.upper()], int(val, 16))
    # push args in listed order (caller pushes last C arg first -> list them
    # in the same order the CPU push sequence runs)
    sp = stack
    for p in a.push:
        sp -= 4
        uc.mem_write(sp, struct.pack('<I', int(p, 16)))
    uc.reg_write(UC_X86_REG_ESP, sp)
    if 'EBP' not in [r.split('=')[0].upper() for r in a.reg]:
        uc.reg_write(UC_X86_REG_EBP, stack)

    md = Cs(CS_ARCH_X86, CS_MODE_32)
    state = {'n': 0, 'stop': False, 'lastwatch': None}

    def hook(uc, addr, size, ud):
        state['n'] += 1
        code = uc.mem_read(addr, min(size, 15))
        ins = next(md.disasm(bytes(code), addr), None)
        txt = f'{ins.mnemonic} {ins.op_str}' if ins else '??'
        if a.trace:
            print(f'[{state["n"]:6d}] {addr:05X}: {txt:36s} | {fmt_reg(uc)}')
        if ins and (ins.mnemonic == 'call' or ins.mnemonic == 'ret'):
            if not a.trace:
                print(f'[{state["n"]:6d}] {addr:05X}: {txt:36s} | {fmt_reg(uc)}')
            # auto-stop on the function's own ret (call depth 0)
            if ins.mnemonic == 'ret' and uc.reg_read(UC_X86_REG_ESP) >= stack:
                state['stop'] = True
                uc.emu_stop()
        if addr in breaks:
            print(f'*** BREAK {addr:05X}: {txt}')
            print('    ' + fmt_reg(uc))
            if a.memdump:
                ma, ml = a.memdump.split(':')
                b = uc.mem_read(int(ma, 16), int(ml, 0))
                print(f'    mem[{ma}] = {bytes(b).hex(" ")}')
        if a.watch:
            wa = int(a.watch, 16)
            cur = struct.unpack('<I', uc.mem_read(wa, 4))[0]
            if state['lastwatch'] is None:
                state['lastwatch'] = cur
            elif cur != state['lastwatch']:
                print(f'*** WATCH [{wa:05X}] {state["lastwatch"]:08x} -> {cur:08x} @ {addr:05X}')
                state['lastwatch'] = cur
        if until is not None and addr == until:
            state['stop'] = True
            uc.emu_stop()
        if state['n'] >= a.maxins:
            state['stop'] = True
            uc.emu_stop()

    uc.hook_add(UC_HOOK_CODE, hook)

    print(f'TRACE HOST: segments={loaded}')
    print(f'start={start:05X} until={until} maxins={a.maxins} breaks={sorted(breaks)}')
    print(f'initial: {fmt_reg(uc)}')
    try:
        uc.emu_start(start, 0xDEADBEEF, count=a.maxins)
    except UcError as e:
        print(f'EMU STOP: {e}')
    print(f'DONE insns={state["n"]} final: {fmt_reg(uc)}')
    if a.memdump:
        ma, ml = a.memdump.split(':')
        try:
            b = uc.mem_read(int(ma, 16), int(ml, 0))
            print(f'mem[{ma}] = {bytes(b).hex(" ")}')
        except UcError as e:
            print(f'memdump failed: {e}')

if __name__ == '__main__':
    main()
