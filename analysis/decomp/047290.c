// sub_47290  @0x47290-0x472AC
// Hex-Rays decompilation, verbatim.
int __cdecl sub_47290(int a1, int a2)
{
  int result; // eax
  int v3; // edx

  result = a1;
  if ( a1 != 0 )
  {
    v3 = *(_DWORD *)(a1 + 2124);
    *(_DWORD *)(a1 + 2124) = a2;
    return v3;
  }
  return result;
}
