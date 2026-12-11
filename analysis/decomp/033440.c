// sub_33440  @0x33440-0x338E7
// Hex-Rays decompilation, verbatim.
int sub_33440()
{
  _DWORD v1[3]; // [esp+0h] [ebp-3Ch] BYREF
  int v2; // [esp+Ch] [ebp-30h]
  int v3; // [esp+10h] [ebp-2Ch]
  signed int i; // [esp+14h] [ebp-28h]
  int v5; // [esp+18h] [ebp-24h]
  unsigned int v6; // [esp+1Ch] [ebp-20h]
  int v7; // [esp+20h] [ebp-1Ch]
  int v8; // [esp+24h] [ebp-18h]
  int v9; // [esp+28h] [ebp-14h]
  int v10; // [esp+2Ch] [ebp-10h]
  int v11; // [esp+30h] [ebp-Ch]
  int v12; // [esp+34h] [ebp-8h]

  v10 = 0;
  while ( v10 == 0 )
  {
    sub_309C0();
    v9 = sub_178E0();
    if ( v9 == 1 || v9 == 83 )
    {
      v10 = -1;
    }
    else if ( v9 == 28 || v9 == 57 )
    {
      if ( dword_69CF4 < 23 || dword_601BC != 3 )
        v10 = 1;
    }
    else
    {
      if ( v9 == 77 && dword_64114 - 1 > dword_601BC )
      {
        if ( dword_601B8 + 6 <= ++dword_601BC )
          dword_601B8 += 3;
      }
      else if ( v9 == 75 && dword_601BC > 0 )
      {
        if ( --dword_601BC < dword_601B8 )
          dword_601B8 -= 3;
      }
      else if ( v9 == 72 && dword_601BC > 2 )
      {
        dword_601BC -= 3;
        if ( dword_601BC < dword_601B8 )
          dword_601B8 -= 3;
      }
      else
      {
        if ( v9 != 80 || dword_64114 - 3 <= dword_601BC )
          goto LABEL_36;
        dword_601BC += 3;
        if ( dword_601B8 + 6 <= dword_601BC )
          dword_601B8 += 3;
      }
      sub_2A1C0(a1: (int)&a1beepWav[1]);
    }
LABEL_36:
    v5 = malloc(a1: 23712);
    sub_2D930(a1: dword_69D84, a2: 0, a3: v5, a4: 312, a5: 0, a6: 0, a7: 0, a8: 0);
    for ( i = 0; i < 6; ++i )
    {
      v11 = i + dword_601B8;
      v3 = sub_23920(a1: i + dword_601B8);
      if ( v11 < dword_64114 )
      {
        v7 = 101 * (i % 3) + 11;
        v8 = 27 * (i / 3) + 9;
        if ( v11 == dword_601BC )
          sub_2D930(a1: dword_643A8, a2: 2, a3: v5, a4: 312, a5: v7 - 6, a6: v8 + 5, a7: 0, a8: 0);
        sub_15B80(a1: 312 * (v8 + 16) + v7 + v5 - 2, a2: 312, a3: 42);
        sub_15B80(a1: v7 + v5 + 23 + 312 * (v8 + 16), a2: 312, a3: 43);
        v6 = (dword_69D64 / 6u) & 3;
        if ( v6 == 3 )
          v6 = 1;
        v6 += 12 * v11;
        v2 = dword_60138 + *(_DWORD *)(dword_60138 + 4 * v6);
        if ( dword_69CF4 >= 23 && *(_BYTE *)(v3 + 8) == 1 )
        {
          v1[0] = dword_653F0;
          v1[1] = 10;
          v1[2] = byte_643F0;
          sub_5664B(a1: v2, a2: v7 + v5 + 312 * v8, a3: 24, a4: 24, a5: 312, a6: (int)v1, a7: 9);
        }
        else
        {
          sub_5664B(a1: v2, a2: v7 + v5 + 312 * v8, a3: 24, a4: 24, a5: 312, a6: 0, a7: 0);
        }
        sub_1FF30(
          a1: dword_643D0,
          a2: *(unsigned __int8 *)(v3 + 8) + 1,
          a3: v7 + v5 + 28 + 312 * (v8 + 6),
          a4: 312,
          a5: 208,
          a6: 0,
          a7: 109);
      }
    }
    i = (dword_69D64 / 5u) & 1;
    if ( dword_601B8 != 0 )
      sub_15B80(a1: v5 + 1710, a2: 312, a3: i + 68);
    if ( dword_601B8 + 6 < dword_64114 )
      sub_15B80(a1: v5 + 20118, a2: 312, a3: i + 70);
    sub_15BD0();
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v5 + 941, a2: 312, a3: 695368, a4: 320, a5: 304, a6: 67);
    free(a1: v5);
    while ( v12 == dword_69D64 )
      ;
    v12 = dword_69D64;
  }
  if ( v10 <= 0 )
    return -1;
  else
    return dword_601BC;
}
