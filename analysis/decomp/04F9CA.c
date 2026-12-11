// sub_4F9CA  @0x4F9CA-0x4FAE2
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F9CA@<al>(
        int ebx0@<ebx>,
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
  char v19; // al
  __int16 v20; // dx
  char result; // al
  int v22; // eax
  int v23; // edi
  __int16 v24; // bx
  int v25; // eax
  int v26; // eax
  int v27; // edi
  __int16 v28; // bx
  _DWORD *v29; // ebx
  int v30; // [esp-Ch] [ebp-Ch]
  int v31; // [esp-8h] [ebp-8h]
  int v32; // [esp-4h] [ebp-4h]

  switch ( ebx0 )
  {
    case 0:
      v19 = sub_50D65(a1: edi0 + ebp0 + 28, a2: esi0 + ebp0 + 28);
      v20 = *(_WORD *)(ebp0 + 4) & 0xB8FF;
      HIBYTE(v20) |= *((_BYTE *)&dword_4E5B4[38] + (v19 & 7) + 2);
      *(_WORD *)(ebp0 + 4) = v20;
      result = (*(int (**)(void))(ebp0 + 118))();
      break;
    case 1:
      v22 = edi0 + ebp0 + 28;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + edi0 + 2);
      *(_WORD *)(ebp0 + 8) |= *(_WORD *)((char *)&dword_4E5B4[19] + edi0 + 2);
      v23 = *(unsigned __int16 *)((char *)dword_4E5A8 + edi0 + 2);
      v24 = *(_WORD *)((char *)&dword_4E5A8[1] + v23 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v24;
      v25 = sub_50F34(a1: v22, a2: v23 + ebp0 + 28);
      result = (*(int (__fastcall **)(int))(ebp0 + 118))(a1: v25);
      break;
    case 2:
      v26 = sub_51640(a1: edi0 + ebp0 + 28);
      result = (*(int (__fastcall **)(int))(ebp0 + 118))(a1: v26);
      break;
    case 3:
      v32 = *(_DWORD *)(edi0 + ebp0 + 28);
      v31 = *(_DWORD *)(edi0 + ebp0 + 32);
      v30 = *(_DWORD *)(edi0 + ebp0 + 34);
      sub_5141F(a1: edi0 + ebp0 + 28);
      v27 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
      v28 = *(_WORD *)((char *)&dword_4E5A8[1] + v27 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v28;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v27 + 2);
      v29 = (_DWORD *)(v27 + ebp0 + 28);
      *(_DWORD *)((char *)v29 + 6) = v30;
      v29[1] = v31;
      *v29 = v32;
      sub_51429(a1: v29);
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    default:
      abort();
  }
  return result;
}
