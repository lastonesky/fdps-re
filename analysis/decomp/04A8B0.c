// sub_4A8B0  @0x4A8B0-0x4A8C6
// Hex-Rays decompilation, verbatim.
int __cdecl sub_4A8B0(int a1, int a2)
{
  int result; // eax
  int v3; // edx

  result = a1;
  if ( a1 != 0 )
  {
    v3 = *(_DWORD *)(a1 + 32);
    *(_DWORD *)(a1 + 32) = a2;
    return v3;
  }
  return result;
}
