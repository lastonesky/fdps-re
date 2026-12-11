// sub_47B5E  @0x47B5E-0x47B7A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_47B5E(int a1, int a2)
{
  int result; // eax
  int v3; // edx

  result = a1;
  if ( a1 != 0 )
  {
    v3 = *(_DWORD *)(a1 + 2164);
    *(_DWORD *)(a1 + 2164) = a2;
    return v3;
  }
  return result;
}
