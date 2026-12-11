// sub_3A630  @0x3A630-0x3A6C2
// Hex-Rays decompilation, verbatim.
int sub_3A630()
{
  int result; // eax
  int i; // [esp+4h] [ebp-8h]
  int v2; // [esp+8h] [ebp-4h]

  v2 = 0;
  for ( i = 0; i < 8; ++i )
  {
    if ( *(_BYTE *)(sub_2CFA0(a1: i) + 1) == 23 || sub_109B0(a1: i) != 0 )
      ++v2;
  }
  result = sub_109B0(a1: 0);
  if ( result != 0 )
  {
    dword_69DA0 = 1;
  }
  else if ( v2 == 8 )
  {
    dword_69DA0 = 2;
  }
  return result;
}
