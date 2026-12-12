#!/usr/bin/env python3
"""Unicorn-based ground-truth executor for FDPS tiled RLE (sub_569CE @0x569CE).
Executes the ORIGINAL x86 bytes from seg_010000.bin with a fake DOS stack frame,
so no decompiler interpretation is involved. Used 2026-12-12 to prove that the
real sub_569CE reads only 12 bytes / 7 tokens and NEVER calls sub_56B39 for
gfx=0x20004 -- while our C reconstruction ran 36 calls and overran the buffer.

Requires: pip install unicorn
"""
from unicorn import *
from unicorn.x86_const import *
seg=open('analysis/seg_010000.bin','rb').read()
CODE=0x569CE
code=seg[CODE-0x10000:CODE-0x10000+(0x56B39-0x569CE)]
data=open('/tmp/face_block.bin','rb').read()
DATA_BASE=0x40014000

uc=Uc(UC_ARCH_X86,UC_MODE_32)
uc.mem_map(0x56000,0x10000); uc.mem_write(CODE,code)
# sub_56B39 too
c2=0x56B39
uc.mem_write(c2, seg[c2-0x10000:c2-0x10000+0x61])
uc.mem_map(0x70000,0x10000)
# globals from gfx=0x20004 packed: low=v10=4, high=v11=2
uc.mem_write(0x70028,(4).to_bytes(2,'little'))
uc.mem_write(0x7002A,(2).to_bytes(2,'little'))
uc.mem_write(0x7002C,(2).to_bytes(2,'little'))
uc.mem_write(0x70026,(2).to_bytes(2,'little'))
uc.mem_write(0x70022,(73).to_bytes(2,'little'))
uc.mem_write(0x70024,(302).to_bytes(2,'little'))
uc.mem_write(0x7002E,(360).to_bytes(2,'little'))
uc.mem_map(DATA_BASE,0x4000); uc.mem_write(DATA_BASE,data)
uc.mem_map(0xa0000,0x20000)  # dst buffer
uc.mem_map(0x90000,0x10000)

# __usercall args: EBP=gfx packed, ESI=src, EDI=dst
# EBP = caller's stack frame; sub_569CE reads [EBP+0x1c]/[+0x1e] = packed gfx
uc.mem_write(0x90000+0x1c,(4).to_bytes(2,'little'))   # low16 = v10 = 4
uc.mem_write(0x90000+0x1e,(2).to_bytes(2,'little'))   # high16 = v11 = 2
uc.reg_write(UC_X86_REG_EBP,0x90000)
uc.reg_write(UC_X86_REG_ESI,DATA_BASE+23)
uc.reg_write(UC_X86_REG_EDI,0xa0000)
uc.reg_write(UC_X86_REG_ESP,0x98000)

st={'n':0,'calls':0,'last':[],'all':[],'bxhist':[]}
def hk(uc,a,s,ud):
    st['n']+=1
    bx=uc.reg_read(UC_X86_REG_EBX)&0xffff
    if a in (0x56a21,0x56a4a,0x56b0e,0x56a3a) and len(st['bxhist'])<40:
        st['bxhist'].append((hex(a),bx))
    st['all'].append((a,hex(uc.reg_read(UC_X86_REG_EDI)),uc.reg_read(UC_X86_REG_ESI)-DATA_BASE))
    if len(st['last'])>6: st['last'].pop(0)
    if a==0x56B39 and st['n']>1: st['calls']+=1
    if st['n']>5000: uc.emu_stop()
uc.hook_add(UC_HOOK_CODE,hk)
try: uc.emu_start(CODE, CODE+len(code), count=5000)
except UcError as e: print("ERR",e)
from collections import Counter
print('bxhist:',st['bxhist'])
print('addr hist:',[(hex(a),c) for a,c in Counter([a for a,_,_ in st['all']]).most_common(15)])
print('ESI range:',min(x[2] for x in st['all']),max(x[2] for x in st['all']))
print('last:',st['last'])
print(f"ins={st['n']} sub56B39_calls={st['calls']} ESI_off={uc.reg_read(UC_X86_REG_ESI)-DATA_BASE} word7002C={int.from_bytes(uc.mem_read(0x7002C,2),'little')}")
