// sub_4A930  @0x4A930-0x4A950
// Hex-Rays decompilation, verbatim.
int __cdecl sub_4A930(int a1, int a2, int a3)
{
  int result; // eax

  if ( a1 != 0 )
  {
    result = a1 + 4 * a2;
    *(_DWORD *)(result + 1684) = a3;
  }
  return result;
}
