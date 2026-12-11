// sub_4F47D  @0x4F47D-0x4F4B7
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F47D@<al>(
        int ebp0@<ebp>,
        int edi0@<edi>,
        _DWORD *esi0@<esi>,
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
  ((void (__fastcall *)(_DWORD, int))loc_506FF)(a1: *esi0, a2: v18 + ebp0 + 28);
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
