// sub_4F322  @0x4F322-0x4F340
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F322@<al>(
        int ebp0@<ebp>,
        int edi0@<edi>,
        __int16 *esi0@<esi>,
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
  __int16 v18; // dx
  __int16 v19; // bx
  int v21; // eax

  sub_506EE(a1: *esi0, a2: ebp0 + 108);
  v21 = sub_50296(a1: edi0 + ebp0 + 28, a2: ebp0 + 108);
  v18 = *(_WORD *)(ebp0 + 4) & 0xB8FF;
  HIBYTE(v18) |= *((_BYTE *)&dword_4E5B4[37] + v21 + 3);
  *(_WORD *)(ebp0 + 4) = v18;
  *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + edi0 + 2);
  *(_WORD *)(ebp0 + 8) |= *(_WORD *)((char *)&dword_4E5B4[19] + edi0 + 2);
  v19 = *(_WORD *)((char *)&dword_4E5A8[1] + *(unsigned __int16 *)((char *)dword_4E5A8 + edi0 + 2) + 2);
  *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
  *(_WORD *)(ebp0 + 4) |= v19;
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
