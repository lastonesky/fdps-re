#!/usr/bin/env python3
"""Unicorn black-box check: original machine code vs reconstructed C.

Currently verifies sub_2FBD0 (scale-blit, pure computation): run the ORIGINAL
x86 bytes at 0x2FBD0 under Unicorn with randomised inputs, capture the output
buffer, and compare against a Python transliteration of the reconstruction.

Usage: .venv/bin/python tools/unicorn_verify.py
"""
import os, struct, random, ctypes, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SEG = os.path.join(ROOT, 'analysis/seg_010000.bin')
SEG_BASE = 0x10000
FN = 0x2FBD0
FN_END = 0x2FD96
MEMSET = 0x42A40

from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import (UC_X86_REG_ESP, UC_X86_REG_EBP, UC_X86_REG_EAX,
                               UC_X86_REG_ECX, UC_X86_REG_EDI, UC_X86_REG_EIP)

code = open(SEG, 'rb').read()[FN - SEG_BASE:FN_END - SEG_BASE]

STACK = 0x90000
STACK_SZ = 0x10000
SRC = 0x100000
SRC_SZ = 0x10000
DST = 0x120000
DST_SZ = 0x10000

DBG=0
DBGCALL=1
def run_orig(a1, a2, a3, a4, a5, a6, a7, a8):
    uc = Uc(UC_ARCH_X86, UC_MODE_32)
    uc.mem_map(0x10000, 0x60000)          # code/seg image
    uc.mem_write(0x10000, open(SEG, 'rb').read())
    uc.mem_write(MEMSET, b'\xC3')  # memset returns immediately; hook does the fill
    uc.mem_map(STACK, STACK_SZ)
    uc.mem_map(SRC, SRC_SZ)
    uc.mem_map(DST, DST_SZ)
    uc.mem_write(SRC, bytes(a1))
    # args pushed right-to-left: a8..a1, then fake return address
    esp = STACK + STACK_SZ - 0x200
    args = [0xDEADBEEF, a1_addr := SRC, a2, a3_addr := DST, a4, a5, a6, a7, a8]
    # proper order: first arg a1 at esp+4
    values = [a1_addr, a2, a3_addr, a4, a5, a6, a7, a8]
    uc.mem_write(esp, struct.pack('<I', 0x11111111))  # fake RET
    off = 4
    for v in values:
        uc.mem_write(esp + off, struct.pack('<I', v & 0xFFFFFFFF)); off += 4
    uc.reg_write(UC_X86_REG_ESP, esp)
    # Watcom memset(dest, val, count) cdecl: stack [ret][dest][val][count]
    def hook(uc_, addr, size, ud):
        if addr == 0x11111111:
            uc_.emu_stop()
        elif addr == MEMSET:
            esp_ = uc_.reg_read(UC_X86_REG_ESP)
            dest = struct.unpack('<I', uc_.mem_read(esp_+4, 4))[0]
            val  = struct.unpack('<I', uc_.mem_read(esp_+8, 4))[0] & 0xFF
            cnt  = struct.unpack('<I', uc_.mem_read(esp_+12, 4))[0]
            if cnt < 0x20000:
                uc_.mem_write(dest, bytes([val])*cnt)
            uc_.reg_write(UC_X86_REG_EAX, dest)
    uc.hook_add(UC_HOOK_CODE, hook)
    try:
        uc.emu_start(FN, 0x11111111, count=5_000_000)
    except Exception as e:
        if DBG==0: print('EMU EXC:', repr(e))
    return bytes(uc.mem_read(DST, DST_SZ))

def py_recon(a1, a2, a3, a4, a5, a6, a7, a8, dst):
    """Direct transliteration of game_interaction.c sub_2FBD0."""
    v12 = a5 // a7
    if a5 % a7: v12 += 1
    v13 = a6 // a8
    if a6 % a8: v13 += 1
    v17 = a8 // 2
    v15 = a8
    v19 = 0
    src = a1  # guest pointer -> SRC-relative
    for i in range(v13):
        v14 = a7
        v16 = a7 // 2
        v18 = 0
        if a8 + v19 > a6: v15 = a6 - v19
        for _j in range(v12):
            if a7 + v18 > a5: v14 = a5 - v18
            v21 = a3
            # Original: fill byte = *(u8 *)(a1 + a2*v17 + v16).
            # v16 advances once per j-iteration, so this must be inside j.
            fill = src[v16 + a2 * v17]
            for _k in range(v15):
                # Original: memset(v21 + v18, fill, v14).
                for x in range(v14):
                    dst[v18 + v21 + x] = fill
                v21 += a4
            v18 += v14
            v16 += a7
            if v16 >= a5:
                v14 = a5 % a7
                v16 = a5 - a5 % a7
        v19 += v15
        a3 += a8 * a4
        v17 += a8
        if v17 >= a6:
            v15 = a6 % a8
            v17 = a6 - a6 % a8

def main():
    random.seed(7)
    # sub_2FBD0(src=320-wide sheet, pitch a2, dst, dstpitch a4, w=a5,h=a6, tile=a7xa8)
    cases = [
        (320, 320, 320, 151, 149, 8, 8),
        (320, 320, 151, 151, 151, 3, 3),
        (320, 320, 320, 151, 149, 7, 5),
    ]
    for idx, (a2, _a2b, a4, a5, a6, a7, a8) in enumerate(cases):
        src = [random.randrange(256) for _ in range(0x10000)]
        global DBG; DBG=idx
        orig = bytearray(run_orig(src, a2, 0, a4, a5, a6, a7, a8))
        recon = bytearray(DST_SZ)
        py_recon(src, a2, 0, a4, a5, a6, a7, a8, recon)
        # compare only the region the blit writes
        span = min(a6 * a4 + a8 + 8, DST_SZ)
        diff = sum(1 for x in range(span) if orig[x] != recon[x])
        ds=[(x,orig[x],recon[x]) for x in range(span) if orig[x]!=recon[x]][:12]
        print(f'case {idx}: diff={diff}/{span} samples={ds}')


if __name__ == '__main__':
    main()
