// sub_23020  @0x23020-0x23280
// Hex-Rays decompilation, verbatim.
int __cdecl sub_23020(int a1, int a2)
{
  _DWORD v3[14]; // [esp+0h] [ebp-4Ch]
  int v4; // [esp+38h] [ebp-14h]
  int v5; // [esp+3Ch] [ebp-10h]
  int v6; // [esp+40h] [ebp-Ch]
  int i; // [esp+44h] [ebp-8h]

  v3[13] = 10608;
  v5 = 1440;
  fseek(a1: a2, a2: 15, a3: 0);
  v6 = malloc(a1: 10608);
  fread(a1: v6, a2: 1, a3: 10608, a4: a2);
  for ( i = 0; i < 13; ++i )
    v3[i] = *(_DWORD *)(v6 + 4 * (i + 12 * a1));
  v4 = v3[12] - v3[0];
  free(a1: v6);
  if ( dword_69CF0 != 0 )
  {
    for ( i = 0; i < dword_69CF0; ++i )
    {
      if ( a1 == dword_64060[i] )
        return i;
    }
    dword_64060[i] = a1;
    dword_60138 = realloc(a1: dword_60138, a2: v4 + dword_6411C);
    fseek(a1: a2, a2: v3[0], a3: 0);
    fread(a1: dword_6411C + dword_60138, a2: 1, a3: v4, a4: a2);
    for ( i = 0; i < 12; ++i )
      *(_DWORD *)(dword_60138 + 4 * (i + 12 * dword_69CF0)) = v3[i] - v3[0] + dword_6411C;
    dword_6411C += v4;
    return dword_69CF0++;
  }
  else
  {
    dword_64060[0] = a1;
    dword_60138 = malloc(a1: v4 + v5);
    fseek(a1: a2, a2: v3[0], a3: 0);
    fread(a1: v5 + dword_60138, a2: 1, a3: v4, a4: a2);
    for ( i = 0; i < 12; ++i )
      *(_DWORD *)(dword_60138 + 4 * i) = v3[i] - v3[0] + v5;
    ++dword_69CF0;
    dword_6411C = v5 + v4;
    return 0;
  }
}
