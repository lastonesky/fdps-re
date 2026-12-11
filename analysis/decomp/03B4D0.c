// sub_3B4D0  @0x3B4D0-0x3B567
// Hex-Rays decompilation, verbatim.
int sub_3B4D0()
{
  int result; // eax

  if ( sub_109B0(a1: 12) != 0 && sub_109B0(a1: 13) != 0 && sub_109B0(a1: 14) != 0 && sub_109B0(a1: 15) != 0 )
    dword_69DA0 = 2;
  if ( sub_109B0(a1: 0) != 0 )
    dword_69DA0 = 1;
  result = (unsigned __int8)byte_640E8;
  if ( byte_640E8 == 1 )
  {
    result = sub_109B0(a1: 91);
    if ( result != 0 )
      dword_69DA0 = 1;
  }
  return result;
}
