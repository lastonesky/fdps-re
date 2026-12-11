// sub_4FB0A  @0x4FB0A-0x4FB6B
// Hex-Rays decompilation, verbatim.
char __usercall sub_4FB0A@<al>(
        int ebp0@<ebp>,
        int edi0@<edi>,
        int a1,
        __int16 a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        int a13,
        int a14,
        __int16 a15)
{
  __int16 v17; // dx
  __int16 v18; // bx
  int v20; // edi
  __int16 v21; // bx
  int v22; // eax

  *(_DWORD *)(ebp0 + 108) = *(_DWORD *)(edi0 + ebp0 + 28);
  *(_DWORD *)(ebp0 + 112) = *(_DWORD *)(edi0 + ebp0 + 32);
  *(_WORD *)(ebp0 + 116) = *(_WORD *)(edi0 + ebp0 + 36);
  *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + edi0 + 2);
  *(_WORD *)(ebp0 + 8) |= *(_WORD *)((char *)&dword_4E5B4[19] + edi0 + 2);
  v20 = *(unsigned __int16 *)((char *)dword_4E5A8 + edi0 + 2);
  v21 = *(_WORD *)((char *)&dword_4E5A8[1] + v20 + 2);
  *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
  *(_WORD *)(ebp0 + 4) |= v21;
  v22 = sub_50296(a1: ebp0 + 108, a2: v20 + ebp0 + 28);
  v17 = *(_WORD *)(ebp0 + 4) & 0xB8FF;
  HIBYTE(v17) |= *((_BYTE *)&dword_4E5B4[37] + v22 + 3);
  *(_WORD *)(ebp0 + 4) = v17;
  *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v20 + 2);
  *(_WORD *)(ebp0 + 8) |= *(_WORD *)((char *)&dword_4E5B4[19] + v20 + 2);
  v18 = *(_WORD *)((char *)&dword_4E5A8[1] + *(unsigned __int16 *)((char *)dword_4E5A8 + v20 + 2) + 2);
  *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
  *(_WORD *)(ebp0 + 4) |= v18;
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
