// sub_1E3C0  @0x1E3C0-0x1E80C
// Hex-Rays decompilation, verbatim.
int sub_1E3C0()
{
  int result; // eax
  int v1; // eax
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // [esp+0h] [ebp-1Ch]
  int v8; // [esp+0h] [ebp-1Ch]
  int v9; // [esp+0h] [ebp-1Ch]
  int v10; // [esp+0h] [ebp-1Ch]
  int v11; // [esp+4h] [ebp-18h]
  int i; // [esp+8h] [ebp-14h]
  int v13; // [esp+8h] [ebp-14h]
  int v14; // [esp+8h] [ebp-14h]
  int v15; // [esp+8h] [ebp-14h]
  int v16; // [esp+8h] [ebp-14h]
  int j; // [esp+8h] [ebp-14h]
  int v18; // [esp+Ch] [ebp-10h]
  int v19; // [esp+Ch] [ebp-10h]
  int v20; // [esp+Ch] [ebp-10h]
  int v21; // [esp+10h] [ebp-Ch]
  char v22; // [esp+18h] [ebp-4h]

  v22 = 0;
  byte_60159 = 0;
  v21 = malloc(a1: 86400);
  sub_2BCF0(a1: v21);
  for ( i = 0; i < dword_60150; ++i )
  {
    v7 = sub_2CFA0(a1: i);
    v18 = *(__int16 *)(v7 + 64);
    v11 = *(__int16 *)(v7 + 66);
    if ( *(_BYTE *)(v7 + 6) == 2
      && (*(_BYTE *)(v7 + 5) & 0x81) == 0
      && *(_BYTE *)(v7 + 37) == 0
      && *(_BYTE *)(v7 + 38) == 0
      && v18 != v11 )
    {
      v19 = v11 / 5 + v18;
      if ( v19 > v11 )
        LOWORD(v19) = *(_WORD *)(v7 + 66);
      *(_WORD *)(v7 + 64) = v19;
      sub_1EDE0(a1: v21, a2: i, a3: 65280, a4: 3);
      v22 = 1;
    }
  }
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  while ( (inp(a1: 986) & 8) != 0 )
    ;
  sub_2F080(a1: v21 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
  if ( v22 != 0 )
    sub_2A1C0(a1: aRestWav_0);
  j___delay(a1: 40);
  free(a1: v21);
  sub_2BC40();
  sub_2DE50(a1: 1);
  result = sub_1FA00(a1: 1);
  if ( dword_69DA0 == 0 )
  {
    result = sub_12B20();
    if ( dword_69DA0 == 0 )
    {
      v1 = sub_1EAD0(a1: (int)aEnyphaseSaf);
      sub_2D8E0(a1: v1);
      sub_2DE50(a1: 0);
      result = sub_1FA00(a1: 0);
      if ( dword_69DA0 == 0 )
      {
        sub_30A30(a1: dword_69CF4, a2: 1);
        result = sub_12960();
        if ( dword_69DA0 == 0 )
        {
          ++dword_69CE8;
          v2 = sub_1EAD0(a1: (int)aPlyphaseSaf);
          dword_69CD0 = 0;
          sub_2D8E0(a1: v2);
          sub_30A30(a1: dword_69CF4, a2: 0);
          sub_2DE50(a1: 2);
          sub_1FA00(a1: 2);
          v13 = sub_34290(a1: 4, a2: 166);
          if ( v13 == -1 )
            v13 = sub_34290(a1: 4, a2: 167);
          if ( v13 != -1 )
          {
            v8 = sub_2CFA0(a1: 4);
            if ( (*(_BYTE *)(v8 + 2 * v13 + 10) & 0x40) != 0
              && *(_BYTE *)(v8 + 5) == 0
              && *(_WORD *)(v8 + 68) != *(_WORD *)(v8 + 70) )
            {
              v14 = sub_27570(a1: 4, a2: 15);
              sub_2D7E0(a1: 4);
              v3 = sub_1F4E0(a1: v14, a2: 13, a3: 4);
              sub_1F310(a1: v3);
            }
          }
          v15 = sub_34290(a1: 8, a2: 177);
          if ( v15 != -1 )
          {
            v9 = sub_2CFA0(a1: 8);
            if ( (*(_BYTE *)(v9 + 2 * v15 + 10) & 0x40) != 0
              && *(_BYTE *)(v9 + 5) == 0
              && *(_WORD *)(v9 + 68) != *(_WORD *)(v9 + 70) )
            {
              v16 = sub_27570(a1: 8, a2: 15);
              sub_2D7E0(a1: 8);
              v4 = sub_1F4E0(a1: v16, a2: 13, a3: 8);
              sub_1F310(a1: v4);
            }
          }
          for ( j = 0; j < dword_60150; ++j )
          {
            v10 = sub_2CFA0(a1: j);
            if ( sub_34290(a1: j, a2: 179) != -1
              && *(_BYTE *)(v10 + 5) == 0
              && *(_WORD *)(v10 + 68) != *(_WORD *)(v10 + 70) )
            {
              v20 = sub_27570(a1: j, a2: 15);
              sub_2D7E0(a1: j);
              v5 = sub_1F4E0(a1: v20, a2: 13, a3: j);
              sub_1F310(a1: v5);
            }
          }
          dword_69CD0 = 1;
          v6 = sub_109B0(a1: 0);
          if ( v6 == 0 )
            v6 = sub_2D7E0(a1: 0);
          result = sub_56523(a1: v6);
          byte_60159 = 1;
        }
      }
    }
  }
  return result;
}
