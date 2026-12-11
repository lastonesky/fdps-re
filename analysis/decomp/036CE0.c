// sub_36CE0  @0x36CE0-0x36E42
// Hex-Rays decompilation, verbatim.
int sub_36CE0()
{
  int result; // eax
  int v1; // [esp+0h] [ebp-40h]
  int k; // [esp+4h] [ebp-3Ch]
  int j; // [esp+38h] [ebp-8h]
  int v4; // [esp+3Ch] [ebp-4h]
  int i; // [esp+54h] [ebp+14h]

  if ( dword_69CE8 == 3 )
    return sub_1FF30(a1: dword_60124, a2: 23, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  sub_23800(a1: dword_69CF4, a2: 5, a3: 0);
  sub_2D7E0(a1: 31);
  for ( i = 0; i < 12; ++i )
    sub_2BC40();
  sub_1FF30(a1: dword_60124, a2: 24, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  for ( j = 15; j <= 18; ++j )
  {
    v4 = sub_2CFA0(a1: j);
    *(_BYTE *)(v4 + 52) &= 0xF0u;
  }
  for ( k = 13; ; ++k )
  {
    result = k;
    if ( k > 13 )
      break;
    v1 = sub_2CFA0(a1: k);
    *(_BYTE *)(v1 + 52) &= 0xF0u;
  }
  return result;
}
