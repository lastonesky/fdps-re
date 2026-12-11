// sub_36920  @0x36920-0x369D2
// Hex-Rays decompilation, verbatim.
int sub_36920()
{
  int result; // eax

  if ( dword_69CE8 == 3 )
  {
    sub_1FF30(a1: dword_60124, a2: 19, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  }
  else if ( dword_69CE8 == 14 )
  {
    sub_1FF30(a1: dword_60124, a2: 21, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  }
  result = sub_23800(a1: 2, a2: dword_69CE8 - 1, a3: 0);
  if ( dword_69CE8 == 3 )
    return sub_1FF30(a1: dword_60124, a2: 20, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  return result;
}
