// sub_394E0  @0x394E0-0x395AC
// Hex-Rays decompilation, verbatim.
int sub_394E0()
{
  int result; // eax
  int i; // [esp+14h] [ebp+14h]
  int j; // [esp+14h] [ebp+14h]

  if ( byte_640E8 == 0 )
  {
    sub_23800(a1: dword_69CF4, a2: 4, a3: 0);
    dword_69CD0 = 0;
    sub_2D550(a1: 96, a2: 336);
    for ( i = 0; i < 12; ++i )
      sub_2BC40();
    sub_2D550(a1: 408, a2: 336);
    for ( j = 0; j < 12; ++j )
      sub_2BC40();
    dword_69CD0 = 1;
    result = sub_1FF30(a1: dword_60124, a2: 8, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    byte_640E8 = 1;
  }
  return result;
}
