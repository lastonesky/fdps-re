// sub_37F40  @0x37F40-0x38057
// Hex-Rays decompilation, verbatim.
void __cdecl __spoils<> sub_37F40(int a1)
{
  int i; // [esp+18h] [ebp+14h]
  int j; // [esp+18h] [ebp+14h]
  int k; // [esp+18h] [ebp+14h]

  if ( byte_640E8 == 0 && *(_BYTE *)(sub_2CFA0(a1) + 6) != 0 )
  {
    dword_69CD0 = 0;
    sub_23800(a1: dword_69CF4, a2: 6, a3: 0);
    sub_2D550(a1: 264, a2: 0);
    for ( i = 0; i < 12; ++i )
      sub_2BC40();
    sub_2D550(a1: 0, a2: 528);
    for ( j = 0; j < 12; ++j )
      sub_2BC40();
    sub_2D550(a1: 768, a2: 528);
    for ( k = 0; k < 12; ++k )
      sub_2BC40();
    dword_69CD0 = 1;
    sub_1FF30(a1: dword_60124, a2: 19, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    byte_640E8 = 1;
  }
}
