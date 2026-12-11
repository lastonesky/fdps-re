// sub_39BE0  @0x39BE0-0x3A043
// Hex-Rays decompilation, verbatim.
int sub_39BE0()
{
  int result; // eax
  int j; // eax
  unsigned int v2; // eax
  _DWORD v3[31]; // [esp+0h] [ebp-B0h]
  int v4; // [esp+7Ch] [ebp-34h]
  int i; // [esp+80h] [ebp-30h]
  int v6; // [esp+84h] [ebp-2Ch]
  int v7; // [esp+88h] [ebp-28h]
  int v8; // [esp+8Ch] [ebp-24h]
  int v9; // [esp+90h] [ebp-20h]
  unsigned int v10; // [esp+94h] [ebp-1Ch]
  int v11; // [esp+98h] [ebp-18h]
  int v12; // [esp+9Ch] [ebp-14h]
  int v13; // [esp+A0h] [ebp-10h]
  int v14; // [esp+A4h] [ebp-Ch]
  int v15; // [esp+A8h] [ebp-8h]
  int v16; // [esp+ACh] [ebp-4h]

  v4 = 0;
  qmemcpy(v3, dword_39B10, 104);
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_64114 )
      break;
    v11 = sub_23920(a1: i);
    if ( *(_WORD *)(v11 + 64) == 0 )
    {
      *((_BYTE *)&v3[26] + v4++) = i;
      *(_WORD *)(v11 + 64) = *(_WORD *)(v11 + 66);
      *(_BYTE *)(v11 + 5) = 0;
      v7 = *(unsigned __int8 *)(v11 + 32);
      v8 = *(unsigned __int8 *)(v11 + 33);
      v6 = v8 * v3[v7];
      dword_643B8 -= v6;
    }
  }
  if ( v4 != 0 )
  {
    if ( dword_69CF0 != 0 )
      free(a1: dword_60138);
    dword_69CF0 = 0;
    v9 = fopen(a1: &aIconCel_1[1], a2: aRb_1);
    for ( i = 0; i < dword_64114; ++i )
      sub_23020(a1: *(unsigned __int8 *)(dword_64108 + 80 * i + 7), a2: v9);
    fclose(a1: v9);
    v13 = sub_2A110(a1: aMiscVfs, a2: aReliveCel);
    for ( j = sub_56523(a1: v13); ; j = free(a1: v14) )
    {
      v2 = (unsigned __int8)sub_5652E(a1: j);
      if ( v2 <= 0x7F )
        break;
      v14 = malloc(a1: 64000);
      memset(a1: v14, a2: 0, a3: 64000);
      sub_2D930(a1: v13, a2: 0, a3: v14, a4: 320, a5: 0, a6: 0, a7: 0, a8: 0);
      for ( i = 0; i < v4; ++i )
      {
        v12 = 16 * i + 23;
        v11 = sub_23920(a1: *((unsigned __int8 *)&v3[26] + i));
        v7 = *(unsigned __int8 *)(v11 + 32);
        v8 = *(unsigned __int8 *)(v11 + 33);
        v6 = v8 * v3[v7];
        v10 = ((unsigned int)dword_69D64 >> 2) & 3;
        if ( v10 == 3 )
          v10 = 1;
        if ( v4 < 7 )
        {
          sub_2D930(a1: dword_643C4, a2: 42, a3: v14, a4: 320, a5: 62, a6: v12 + 3, a7: 0, a8: 0);
          sub_2D930(a1: dword_643C4, a2: 43, a3: v14, a4: 320, a5: 87, a6: v12 + 3, a7: 0, a8: 0);
          sub_1FF30(
            a1: dword_643D0,
            a2: *(unsigned __int8 *)(v11 + 8) + 1,
            a3: 320 * v12 + v14 + 93,
            a4: 320,
            a5: 208,
            a6: 0,
            a7: 109);
          sub_2D930(a1: dword_643C4, a2: 58, a3: v14, a4: 320, a5: 180, a6: v12 + 4, a7: 0, a8: 0);
          sub_17520(a1: v14 + 199 + 320 * (v12 + 4), a2: 320, a3: v8, a4: 2, a5: 0);
          sub_2D930(a1: dword_643C4, a2: 41, a3: v14, a4: 320, a5: 214, a6: v12 + 3, a7: 0, a8: 0);
          sub_17520(a1: v14 + 227 + 320 * (v12 + 4), a2: 320, a3: v6, a4: 6, a5: 0);
          v15 = dword_60138 + *(_DWORD *)(48 * *((unsigned __int8 *)&v3[26] + i) + dword_60138 + 4 * v10);
          sub_5664B(a1: v15, a2: v14 + 64 + 320 * (v12 - 13), a3: 24, a4: 24, a5: 320, a6: 0, a7: 0);
        }
      }
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      memmove(a1: 655360, a2: v14, a3: 64000);
      while ( v16 == dword_69D64 )
        ;
      v16 = dword_69D64;
    }
    sub_56523(a1: v2);
    if ( dword_643B8 < 0 )
      dword_643B8 = 0;
    return free(a1: v13);
  }
  return result;
}
