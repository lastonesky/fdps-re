// sub_4A8D0  @0x4A8D0-0x4A8E6
// Hex-Rays decompilation, verbatim.
int __cdecl sub_4A8D0(int a1, int a2)
{
  int result; // eax
  int v3; // edx

  result = a1;
  if ( a1 != 0 )
  {
    v3 = *(_DWORD *)(a1 + 36);
    *(_DWORD *)(a1 + 36) = a2;
    return v3;
  }
  return result;
}
