// sub_3B0C0  @0x3B0C0-0x3B13E
// Hex-Rays decompilation, verbatim.
int sub_3B0C0()
{
  int result; // eax
  int i; // [esp+0h] [ebp-8h]
  int v2; // [esp+4h] [ebp-4h]

  sub_39B80();
  for ( i = 11; i < dword_60150; ++i )
  {
    v2 = sub_2CFA0(a1: i);
    if ( *(_BYTE *)(v2 + 6) == 1 )
      *(_BYTE *)(v2 + 5) = 1;
  }
  sub_23950();
  sub_21620(a1: (int)&aDawin22Dat[2], a2: &aDawin22Dat[2]);
  result = sub_39BE0();
  dword_69CF4 = 23;
  return result;
}
