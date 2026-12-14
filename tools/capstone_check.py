#!/usr/bin/env python3
"""Capstone cross-check helper for the FDPS reconstruction.

The Hex-Rays pseudocode in analysis/decomp/<EA>.c is the source of truth, but a
few idioms (bit tests, LOWORD/HIWORD assignments, __CFSHL__, scale factors) are
easy to misread. This tool dumps the ORIGINAL machine bytes from the segment
image and disassembles them with capstone so a reconstruction can be verified
against the real instruction stream.

Segment layout (linear address -> file):
    0x10000 -> analysis/seg_010000.bin   (covers 0x10000..0x58000)
    0x60000 -> analysis/seg_060000.bin
    0x70000 -> analysis/seg_070000.bin

Usage:
    .venv/bin/python tools/capstone_check.py disasm 0x2B280 0x2B320
    .venv/bin/python tools/capstone_check.py bytes  0x2FBD0 0x2FBE0
"""
import sys, os

SEGS = [
    (0x10000, 0x10000 + 294912, 'analysis/seg_010000.bin'),
    (0x60000, 0x60000 + 16384,  'analysis/seg_060000.bin'),
    (0x70000, 0x70000 + 53,     'analysis/seg_070000.bin'),
]

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def read_linear(addr, size):
    for lo, hi, rel in SEGS:
        if lo <= addr and addr + size <= hi:
            path = os.path.join(ROOT, rel)
            with open(path, 'rb') as f:
                f.seek(addr - lo)
                return f.read(size)
    raise ValueError(f'address 0x{addr:X}..0x{addr+size:X} not in any segment image')


def main():
    if len(sys.argv) < 4:
        print(__doc__)
        return 1
    cmd = sys.argv[1]
    start = int(sys.argv[2], 0)
    end = int(sys.argv[3], 0)
    data = read_linear(start, end - start)
    if cmd == 'bytes':
        for i in range(0, len(data), 16):
            chunk = data[i:i+16]
            print(f'{start+i:06X}: ' + ' '.join(f'{b:02X}' for b in chunk))
        return 0
    if cmd == 'disasm':
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        md.detail = False
        for ins in md.disasm(data, start):
            print(f'{ins.address:06X}:  {ins.bytes.hex():<20s} {ins.mnemonic:<8s} {ins.op_str}')
        return 0
    print(f'unknown command: {cmd}')
    return 1


if __name__ == '__main__':
    sys.exit(main())
