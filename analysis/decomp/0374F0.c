// sub_374F0  @0x374F0-0x37601
// Hex-Rays decompilation, verbatim.
int sub_374F0()
{
  int result; // eax
  int i; // [esp+14h] [ebp+14h]
  int j; // [esp+14h] [ebp+14h]

  if ( dword_69CE8 == 3 )
  {
    sub_23800(a1: dword_69CF4, a2: 1, a3: 0);
    return sub_1FF30(a1: dword_60124, a2: 18, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  }
  else if ( dword_69CE8 > 13 )
  {
    sub_23800(a1: dword_69CF4, a2: 11, a3: 0);
    return sub_1FF30(a1: dword_60124, a2: 19, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  }
  else
  {
    sub_23800(a1: dword_69CF4, a2: dword_69CE8 - 4, a3: 0);
    sub_2D550(a1: 72, a2: 216);
    for ( i = 0; i < 12; ++i )
      sub_2BC40();
    result = sub_2D550(a1: 360, a2: 216);
    for ( j = 0; j < 12; ++j )
    {
      sub_2BC40();
      result = j;
    }
  }
  return result;
}
