// sub_160D0  @0x160D0-0x16120
// Hex-Rays decompilation, verbatim.
int __cdecl sub_160D0(int a1)
{
  int i; // [esp+0h] [ebp-8h]

  for ( i = 0; ; ++i )
  {
    if ( i >= 4 )
      return -1;
    if ( *(_DWORD *)(a1 + 4 * i) == 0 )
      break;
  }
  return i;
}
