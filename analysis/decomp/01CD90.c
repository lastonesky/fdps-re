// sub_1CD90  @0x1CD90-0x1D597
// Hex-Rays decompilation, verbatim.
int *__cdecl sub_1CD90(int a1, int a2)
{
  int v3; // [esp+168h] [ebp-38h]
  int v4; // [esp+16Ch] [ebp-34h]
  int v5; // [esp+170h] [ebp-30h]
  int v6; // [esp+174h] [ebp-2Ch]
  int v7; // [esp+178h] [ebp-28h]
  int v8; // [esp+17Ch] [ebp-24h]
  int i; // [esp+180h] [ebp-20h]
  int j; // [esp+180h] [ebp-20h]
  int v11; // [esp+184h] [ebp-1Ch]
  int v12; // [esp+188h] [ebp-18h]
  int v13; // [esp+18Ch] [ebp-14h]
  int v14; // [esp+190h] [ebp-10h]
  int v15; // [esp+194h] [ebp-Ch]
  int v16; // [esp+198h] [ebp-8h]

  sub_1D5A0(a1: &dword_64014, a2);
  if ( sub_137E0(a1, a2) == 1 )
    sub_1D5A0(a1: &dword_6401C, a2: a1);
  else
    dword_6401C = -1;
  v6 = sub_2CFA0(a1);
  v7 = sub_2CFA0(a1: a2);
  if ( *(_BYTE *)(v6 + 6) != 0 )
    v11 = 1;
  else
    v11 = 2;
  if ( *(_BYTE *)(v7 + 6) != 0 )
    v12 = 1;
  else
    v12 = 2;
  v13 = *(__int16 *)(v6 + 64);
  v14 = *(__int16 *)(v6 + 66);
  v15 = *(__int16 *)(v7 + 64);
  v16 = *(__int16 *)(v7 + 66);
  v3 = malloc(a1: 86400);
  v4 = dword_6401C + v3 + 360 * (dword_64020 + 24) + 24;
  v5 = dword_64014 + v3 + 360 * (dword_64018 + 24) + 24;
  for ( i = 0; i < 16; i += 6 )
  {
    sub_2BCF0(a1: v3);
    if ( dword_6401C != -1 )
    {
      if ( v14 > 0 )
        sub_1CAD0(a1: v4, a2: 360, a3: v11, a4: (v14 + 41 * v13 - 1) / v14, a5: 1, a6: i);
      else
        sub_1CAD0(a1: v4, a2: 360, a3: v11, a4: 0, a5: 1, a6: i);
    }
    if ( v16 > 0 )
      sub_1CAD0(a1: v5, a2: 360, a3: v12, a4: (v16 + 41 * v15 - 1) / v16, a5: 1, a6: i);
    else
      sub_1CAD0(a1: v5, a2: 360, a3: v12, a4: 0, a5: 1, a6: i);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v3 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v8 == dword_69D64 )
      ;
    v8 = dword_69D64;
  }
  for ( j = 0; j < 16; j += 6 )
  {
    sub_2BCF0(a1: v3);
    if ( dword_6401C != -1 )
    {
      if ( v14 > 0 )
        sub_1CAD0(a1: v4, a2: 360, a3: v11, a4: (v14 + 41 * v13 - 1) / v14, a5: 26, a6: j);
      else
        sub_1CAD0(a1: v4, a2: 360, a3: v11, a4: 0, a5: 26, a6: j);
    }
    if ( v16 > 0 )
      sub_1CAD0(a1: v5, a2: 360, a3: v12, a4: (v16 + 41 * v15 - 1) / v16, a5: 26, a6: j);
    else
      sub_1CAD0(a1: v5, a2: 360, a3: v12, a4: 0, a5: 26, a6: j);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v3 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v8 == dword_69D64 )
      ;
    v8 = dword_69D64;
  }
  sub_2BCF0(a1: v3);
  if ( dword_6401C != -1 )
  {
    if ( v14 > 0 )
      sub_1CAD0(a1: v4, a2: 360, a3: v11, a4: (v14 + 41 * v13 - 1) / v14, a5: 0, a6: 0);
    else
      sub_1CAD0(a1: v4, a2: 360, a3: v11, a4: 0, a5: 0, a6: 0);
  }
  if ( v16 > 0 )
    sub_1CAD0(a1: v5, a2: 360, a3: v12, a4: (v16 + 41 * v15 - 1) / v16, a5: 0, a6: 0);
  else
    sub_1CAD0(a1: v5, a2: 360, a3: v12, a4: 0, a5: 0, a6: 0);
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  while ( (inp(a1: 986) & 8) != 0 )
    ;
  sub_2F080(a1: v3 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
  free(a1: v3);
  return &dword_64014;
}
