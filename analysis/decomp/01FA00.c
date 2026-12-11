// sub_1FA00  @0x1FA00-0x1FBCF
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1FA00(int a1)
{
  int result; // eax
  int k; // [esp+0h] [ebp-18h]
  int v3; // [esp+4h] [ebp-14h]
  int v4; // [esp+4h] [ebp-14h]
  int v5; // [esp+8h] [ebp-10h]
  int v6; // [esp+8h] [ebp-10h]
  int i; // [esp+Ch] [ebp-Ch]
  int j; // [esp+Ch] [ebp-Ch]
  _BYTE v9[4]; // [esp+14h] [ebp-4h] BYREF

  for ( i = 0; i < dword_60150; ++i )
  {
    v3 = sub_2CFA0(a1: i);
    if ( *(_BYTE *)(v3 + 37) != 0 && *(unsigned __int8 *)(v3 + 6) == a1 && (*(_BYTE *)(v3 + 5) & 1) == 0 )
    {
      v5 = *(unsigned __int16 *)(v3 + 64);
      dword_64038 = *(unsigned __int16 *)(v3 + 66) / 10;
      v6 = v5 - dword_64038;
      if ( v6 < 0 )
        LOWORD(v6) = 0;
      *(_WORD *)(v3 + 64) = v6;
      dword_69CD0 = 0;
      sub_2D7E0(a1: i);
      v9[0] = i;
      sub_26DD0(a1: 1, a2: (int)v9, a3: aPoseffSaf);
      sub_1F4E0(a1: dword_64038, a2: 0, a3: i);
      sub_1F310();
      dword_69CD0 = 1;
    }
  }
  sub_1D690();
  funcs_12A48[dword_69CF4]();
  for ( j = 0; ; ++j )
  {
    result = j;
    if ( j >= dword_60150 )
      break;
    v4 = sub_2CFA0(a1: j);
    for ( k = 0; k < 6; ++k )
    {
      if ( *(unsigned __int8 *)(v4 + 6) == a1
        && (*(_BYTE *)(v4 + 5) & 1) == 0
        && *(_BYTE *)(k + v4 + 34) != 0
        && --*(_BYTE *)(k + v4 + 34) == 0 )
      {
        dword_69CD0 = 0;
        sub_24D40(a1: j);
      }
    }
  }
  return result;
}
