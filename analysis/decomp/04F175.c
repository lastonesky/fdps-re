// sub_4F175  @0x4F175-0x4F1BC
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F175@<al>(
        int ebp0@<ebp>,
        int edi0@<edi>,
        int esi0@<esi>,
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
  int v18; // edi
  __int16 v19; // bx

  v18 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
  v19 = *(_WORD *)((char *)&dword_4E5A8[1] + v18 + 2);
  *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
  *(_WORD *)(ebp0 + 4) |= v19;
  *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v18 + 2);
  *(_DWORD *)(v18 + ebp0 + 28) = *(_DWORD *)esi0;
  *(_DWORD *)(v18 + ebp0 + 32) = *(_DWORD *)(esi0 + 4);
  *(_WORD *)(v18 + ebp0 + 36) = *(_WORD *)(esi0 + 8);
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
