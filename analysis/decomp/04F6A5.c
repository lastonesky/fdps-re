// sub_4F6A5  @0x4F6A5-0x4F8C0
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F6A5@<al>(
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
  int v18; // edi
  __int16 v19; // bx
  int v20; // esi
  char result; // al
  int v22; // edi
  __int16 v23; // bx
  int v24; // esi
  int v25; // edi
  __int16 v26; // bx
  int v27; // esi
  int v28; // edi
  __int16 v29; // bx
  int v30; // esi
  int v31; // edi
  __int16 v32; // bx
  int v33; // esi
  int v34; // edi
  __int16 v35; // bx
  int v36; // esi
  int v37; // edi
  __int16 v38; // bx
  int v39; // esi

  switch ( ebx0 )
  {
    case 0:
      v18 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
      v19 = *(_WORD *)((char *)&dword_4E5A8[1] + v18 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v19;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v18 + 2);
      v20 = v18 + ebp0 + 28;
      *(_DWORD *)v20 = 0;
      *(_DWORD *)(v20 + 4) = 0x80000000;
      *(_WORD *)(v20 + 8) = 0x3FFF;
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    case 1:
      v22 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
      v23 = *(_WORD *)((char *)&dword_4E5A8[1] + v22 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v23;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v22 + 2);
      v24 = v22 + ebp0 + 28;
      *(_DWORD *)v24 = -853832962;
      *(_DWORD *)(v24 + 4) = -728074165;
      *(_WORD *)(v24 + 8) = 0x4000;
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    case 2:
      v25 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
      v26 = *(_WORD *)((char *)&dword_4E5A8[1] + v25 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v26;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v25 + 2);
      v27 = v25 + ebp0 + 28;
      *(_DWORD *)v27 = 1545072828;
      *(_DWORD *)(v27 + 4) = -1196803287;
      *(_WORD *)(v27 + 8) = 0x3FFF;
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    case 3:
      v28 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
      v29 = *(_WORD *)((char *)&dword_4E5A8[1] + v28 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v29;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v28 + 2);
      v30 = v28 + ebp0 + 28;
      *(_DWORD *)v30 = 560513589;
      *(_DWORD *)(v30 + 4) = -922690910;
      *(_WORD *)(v30 + 8) = 0x4000;
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    case 4:
      v31 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
      v32 = *(_WORD *)((char *)&dword_4E5A8[1] + v31 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v32;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v31 + 2);
      v33 = v31 + ebp0 + 28;
      *(_DWORD *)v33 = -70256743;
      *(_DWORD *)(v33 + 4) = -1709139324;
      *(_WORD *)(v33 + 8) = 16381;
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    case 5:
      v34 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
      v35 = *(_WORD *)((char *)&dword_4E5A8[1] + v34 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v35;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v34 + 2);
      v36 = v34 + ebp0 + 28;
      *(_DWORD *)v36 = -774932052;
      *(_DWORD *)(v36 + 4) = -1317922825;
      *(_WORD *)(v36 + 8) = 16382;
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    case 6:
      v37 = *(unsigned __int16 *)((char *)&dword_4E5A8[1] + edi0);
      v38 = *(_WORD *)((char *)&dword_4E5A8[1] + v37 + 2);
      *(_WORD *)(ebp0 + 4) &= 0xC7FFu;
      *(_WORD *)(ebp0 + 4) |= v38;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v37 + 2);
      v39 = v37 + ebp0 + 28;
      *(_DWORD *)v39 = 0;
      *(_DWORD *)(v39 + 4) = 0;
      *(_WORD *)(v39 + 8) = 0;
      *(_WORD *)(ebp0 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + v37 + 2);
      *(_WORD *)(ebp0 + 8) |= *(_WORD *)((char *)&dword_4E5B4[18] + v37);
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    default:
      abort();
  }
  return result;
}
