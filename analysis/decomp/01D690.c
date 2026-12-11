// sub_1D690  @0x1D690-0x1D956
// Hex-Rays decompilation, verbatim.
int sub_1D690()
{
  int result; // eax
  _DWORD v1[80]; // [esp+0h] [ebp-18Ch]
  _DWORD v2[5]; // [esp+140h] [ebp-4Ch] BYREF
  int v3; // [esp+154h] [ebp-38h]
  int v4; // [esp+158h] [ebp-34h]
  int v5; // [esp+15Ch] [ebp-30h]
  int v6; // [esp+160h] [ebp-2Ch]
  int i; // [esp+164h] [ebp-28h]
  int v8; // [esp+168h] [ebp-24h]
  int v9; // [esp+16Ch] [ebp-20h]
  int j; // [esp+170h] [ebp-1Ch]
  int k; // [esp+174h] [ebp-18h]
  int v12; // [esp+178h] [ebp-14h]
  int v13; // [esp+17Ch] [ebp-10h]
  unsigned __int8 *v14; // [esp+180h] [ebp-Ch]
  int v15; // [esp+184h] [ebp-8h] BYREF
  _BOOL1 v16; // [esp+188h] [ebp-4h]

  v8 = 0;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_60150 )
      break;
    v14 = (unsigned __int8 *)sub_2CFA0(a1: i);
    v12 = *v14;
    v9 = v14[1];
    if ( (v14[5] & 1) == 0 && *((_WORD *)v14 + 32) == 0 )
      v1[v8++] = i;
  }
  if ( v8 != 0 )
  {
    for ( j = 0; j < 13; ++j )
    {
      for ( i = 0; i < v8; ++i )
      {
        v14 = (unsigned __int8 *)sub_2CFA0(a1: v1[i]);
        v14[3] = j % 4;
      }
      sub_2BC40();
    }
    for ( i = 0; i < v8; ++i )
    {
      v14 = (unsigned __int8 *)sub_2CFA0(a1: v1[i]);
      v14[5] = 1;
    }
    v2[0] = malloc(a1: 86400);
    v2[1] = 360;
    v2[2] = 240;
    v3 = sub_39A60(a1: dword_643BC, a2: aExploSaf, a3: &v15);
    v5 = 0;
    v6 = 0;
    v15 = sub_144D0(a1: v3);
    for ( k = 0; k < v15; ++k )
    {
      sub_2BCF0(a1: v2[0]);
      for ( i = 0; i < v8; ++i )
      {
        v14 = (unsigned __int8 *)sub_2CFA0(a1: v1[i]);
        v2[3] = 24 * *v14 - dword_69CE4;
        v2[4] = 24 * v14[1] - dword_69CE0 - 6;
        v16 = i == 0;
        v4 = k;
        sub_14140(a1: v2, a2: i == 0);
      }
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v2[0] + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
      while ( v13 == dword_69D64 )
        ;
      v13 = dword_69D64;
    }
    return free(a1: v2[0]);
  }
  return result;
}
