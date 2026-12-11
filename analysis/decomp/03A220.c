// sub_3A220  @0x3A220-0x3A286
// Hex-Rays decompilation, verbatim.
int sub_3A220()
{
  int result; // eax

  result = sub_109B0(a1: 0);
  if ( result != 0 )
  {
    dword_69DA0 = 1;
  }
  else
  {
    result = sub_109B0(a1: 4);
    if ( result != 0 )
    {
      result = sub_1FF30(a1: dword_60124, a2: 13, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      dword_69DA0 = 2;
    }
  }
  return result;
}
