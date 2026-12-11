// sub_472D0  @0x472D0-0x472F0
// Hex-Rays decompilation, verbatim.
int __cdecl sub_472D0(int a1, int a2, int a3)
{
  int result; // eax

  if ( a1 != 0 )
  {
    result = a1 + 4 * a2;
    *(_DWORD *)(result + 2132) = a3;
  }
  return result;
}
