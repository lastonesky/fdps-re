// sub_309C0  @0x309C0-0x30A30
// Hex-Rays decompilation, verbatim.
int sub_309C0()
{
  int result; // eax

  result = dword_69D74;
  if ( dword_69D74 != dword_69D64 )
  {
    if ( ++dword_60170 == 75 )
    {
      if ( dword_69D54 != -1 && byte_60008 != 0 && sub_3C458() )
        sub_3C5CB(a1: dword_69D54 + 1);
      dword_60170 = 0;
    }
    dword_69D74 = dword_69D64;
    return dword_69D64;
  }
  return result;
}
