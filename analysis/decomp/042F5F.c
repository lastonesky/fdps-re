// uncget_file  @0x42F5F-0x42F77
// Hex-Rays decompilation, verbatim.
int __cdecl uncget_file(int a1, int a2)
{
  return ungetc(a1, a2: *(_DWORD *)(a2 + 8));
}
