// sub_4F8C0  @0x4F8C0-0x4F9CA
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F8C0@<al>(
        int ebx0@<ebx>,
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
  int v18; // eax
  char result; // al
  int v20; // eax
  int v21; // edi
  __int16 v22; // bx
  int v23; // eax
  int v24; // edi
  __int16 v25; // bx
  int v26; // esi

  switch ( ebx0 )
  {
    case 0:
      v18 = sub_5146C(a1: edi0 + ebp0 + 28);
      result = (*(int (__fastcall **)(int))(ebp0 + 118))(a1: v18);
      break;
    case 1:
      v20 = edi0 + ebp0 + 28;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + edi0 + 2);
      *(_WORD *)(ebp0 + 8) |= *(_WORD *)((char *)&dword_4E5B4[19] + edi0 + 2);
      v21 = *(unsigned __int16 *)((char *)dword_4E5A8 + edi0 + 2);
      v22 = *(_WORD *)((char *)&dword_4E5A8[1] + v21 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v22;
      v23 = sub_50F4D(a1: v20, a2: v21 + ebp0 + 28);
      result = (*(int (__fastcall **)(int))(ebp0 + 118))(a1: v23);
      break;
    case 2:
      sub_51436(a1: edi0 + ebp0 + 28);
      v24 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
      v25 = *(_WORD *)((char *)&dword_4E5A8[1] + v24 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v25;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v24 + 2);
      v26 = v24 + ebp0 + 28;
      *(_DWORD *)v26 = 0;
      *(_DWORD *)(v26 + 4) = 0x80000000;
      *(_WORD *)(v26 + 8) = 0x3FFF;
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    default:
      abort();
  }
  return result;
}
