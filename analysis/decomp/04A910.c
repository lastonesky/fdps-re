// sub_4A910  @0x4A910-0x4A925
// Hex-Rays decompilation, verbatim.
int __cdecl sub_4A910(int a1, int a2)
{
  int result; // eax

  result = *(_DWORD *)(a1 + 420);
  *(_DWORD *)(a1 + 420) = a2;
  return result;
}
