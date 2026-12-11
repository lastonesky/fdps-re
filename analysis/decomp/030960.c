// sub_30960  @0x30960-0x309B1
// Hex-Rays decompilation, verbatim.
int __cdecl sub_30960(int a1)
{
  int result; // eax

  if ( byte_60008 == 0 )
    a1 = -1;
  result = a1;
  dword_69D54 = a1;
  if ( a1 == -1 )
    return sub_3C217();
  if ( byte_60008 != 0 )
    return sub_3C5CB(a1: dword_69D54 + 1);
  return result;
}
