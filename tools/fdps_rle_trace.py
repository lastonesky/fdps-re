#!/usr/bin/env python3
"""Offline tracer for FDPS tiled RLE (sub_569CE / sub_56B39).
Feeds a raw CEL block through the token rules recovered from objdump of
0569CE.c / 056B39.c and reports where the 16-bit BX counter crosses zero.

Usage: fdps_rle_trace.py <block.bin> <start_offset> [bx_init]
  block    raw resource bytes (e.g. dumped fdps_m32_tab entry)
  start    byte offset of first token (e.g. 23 = 0x17 for CEL payload)
  bx_init  initial BX counter (default 302 = word_70024)

Token classes (n = (token & 0x3F) + 1), from raw asm:
  00-3F: BX -= n        ESI += 1 (lodsb colour)
  40-7F: BX -= 2*n      ESI += 1 (lodsb colour)
  80-BF: BX -= n        ESI += 1 + n
  C0-FF: BX -= n        ESI += 1
BX is 16-bit; 'or bx,bx; jnz' loops until BX hits exactly 0. A sequence
whose n values skip over zero produces an unbounded loop (the observed crash).
"""
import sys

def i16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v

def trace(data, start, bx_init=302, max_steps=2000):
    src = start
    bx = i16(bx_init)
    hist = []
    for step in range(max_steps):
        if src >= len(data):
            return hist, f"OUT_OF_DATA src={src} len={len(data)}"
        tok = data[src]; src += 1
        b1 = (tok << 1) & 0xFF
        n = (tok & 0x3F) + 1
        if not (tok & 0x80):
            if b1 & 0x80:      # 40-7F
                bx = i16(bx - 2*n); esi_inc = 1; cls = '40-7F'
            else:              # 00-3F
                bx = i16(bx - n); esi_inc = 1; cls = '00-3F'
        else:
            if b1 & 0x80:      # C0-FF
                bx = i16(bx - n); esi_inc = 1; cls = 'C0-FF'
            else:              # 80-BF
                bx = i16(bx - n); esi_inc = 1 + n; cls = '80-BF'
        src += esi_inc - 1     # lodsb already counted the +1
        hist.append((step, tok, cls, n, bx, src))
        if bx == 0:
            return hist, f"ZERO at step {step}, src={src}"
    return hist, f"NO_ZERO after {max_steps} steps (bx={bx}, src={src})"

if __name__ == '__main__':
    if len(sys.argv) < 3:
        print(__doc__); sys.exit(1)
    data = open(sys.argv[1], 'rb').read()
    start = int(sys.argv[2], 0)
    bx0 = int(sys.argv[3], 0) if len(sys.argv) > 3 else 302
    hist, status = trace(data, start, bx0)
    for step, tok, cls, n, bx, src in hist[:40]:
        print(f'{step:3d}: off=0x{src-1:04x} tok=0x{tok:02x} {cls} n={n:2d} bx={bx:6d}')
    print(status)
