// sub_4FC62  @0x4FC62-0x4FC8E
// Hex-Rays decompilation, verbatim.
char __usercall sub_4FC62@<al>(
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
  *(_DWORD *)(esi0 + ebp0 + 28) = *(_DWORD *)(edi0 + ebp0 + 28);
  *(_DWORD *)(esi0 + ebp0 + 32) = *(_DWORD *)(edi0 + ebp0 + 32);
  *(_WORD *)(esi0 + ebp0 + 36) = *(_WORD *)(edi0 + ebp0 + 36);
  *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + esi0 + 2);
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
