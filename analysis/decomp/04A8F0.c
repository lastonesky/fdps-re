// sub_4A8F0  @0x4A8F0-0x4A905
// Hex-Rays decompilation, verbatim.
int __cdecl sub_4A8F0(int a1, int a2)
{
  int result; // eax

  result = *(_DWORD *)(a1 + 416);
  *(_DWORD *)(a1 + 416) = a2;
  return result;
}
