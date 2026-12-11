// sub_3A990  @0x3A990-0x3AA11
// Hex-Rays decompilation, verbatim.
int sub_3A990()
{
  int result; // eax
  int i; // [esp+0h] [ebp-8h]

  if ( byte_640E8 != 0 )
  {
    for ( i = 0; i < 9; ++i )
      *(_BYTE *)(sub_2CFA0(a1: i) + 5) = 0;
    *(_BYTE *)(sub_2CFA0(a1: 52) + 52) = 0;
  }
  sub_23950();
  sub_21620(a1: (int)&aCwin14Dat[2], a2: &aCwin14Dat[2]);
  result = sub_39BE0();
  dword_69CF4 = 15;
  return result;
}
