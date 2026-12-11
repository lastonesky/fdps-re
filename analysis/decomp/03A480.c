// sub_3A480  @0x3A480-0x3A56F
// Hex-Rays decompilation, verbatim.
int sub_3A480()
{
  int result; // eax

  if ( sub_109B0(a1: 0) != 0 )
    dword_69DA0 = 1;
  if ( dword_69CE8 > 3 && sub_109B0(a1: 19) != 0 )
    dword_69DA0 = 1;
  result = sub_109B0(a1: 15);
  if ( result != 0 )
  {
    result = sub_109B0(a1: 16);
    if ( result != 0 )
    {
      result = sub_109B0(a1: 17);
      if ( result != 0 )
      {
        result = sub_109B0(a1: 18);
        if ( result != 0 )
        {
          if ( byte_640E9 != 0 )
          {
            result = sub_1FF30(a1: dword_60124, a2: 35, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
            dword_69DA0 = 2;
          }
          else
          {
            dword_69DA0 = 1;
            return sub_1FF30(a1: dword_60124, a2: 27, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
          }
        }
      }
    }
  }
  return result;
}
