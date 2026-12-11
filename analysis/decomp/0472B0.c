// sub_472B0  @0x472B0-0x472CC
// Hex-Rays decompilation, verbatim.
int __cdecl sub_472B0(int a1, int a2)
{
  int result; // eax
  int v3; // edx

  result = a1;
  if ( a1 != 0 )
  {
    v3 = *(_DWORD *)(a1 + 2128);
    *(_DWORD *)(a1 + 2128) = a2;
    return v3;
  }
  return result;
}
