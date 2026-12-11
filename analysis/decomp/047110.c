// sub_47110  @0x47110-0x4712C
// Hex-Rays decompilation, verbatim.
int __cdecl sub_47110(int a1, int a2)
{
  int result; // eax

  if ( a1 != 0 )
  {
    result = a1 + 4 * *(_DWORD *)(a1 + 40);
    *(_DWORD *)(result + 24) = a2;
  }
  return result;
}
