// sub_37660  @0x37660-0x3773B
// Hex-Rays decompilation, verbatim.
int sub_37660()
{
  int i; // [esp+14h] [ebp+14h]
  int j; // [esp+14h] [ebp+14h]

  if ( dword_69CE8 == 4 )
  {
    sub_23800(a1: dword_69CF4, a2: 5, a3: 0);
    return sub_1FF30(a1: dword_60124, a2: 15, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  }
  else
  {
    sub_23800(a1: dword_69CF4, a2: 4, a3: 0);
    sub_2D7E0(a1: 52);
    for ( i = 0; i < 12; ++i )
      sub_2BC40();
    sub_2D7E0(a1: 44);
    for ( j = 0; j < 12; ++j )
      sub_2BC40();
    return sub_1FF30(a1: dword_60124, a2: 15, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  }
}
