// sub_4B2BD  @0x4B2BD-0x4B2F0
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_4B2BD(_DWORD *a1, int a2, int a3)
{
  _DWORD *result; // eax
  int i; // edx

  result = a1;
  for ( i = 0; i < 512 && *result != -1; ++i )
  {
    if ( a2 == *result && a3 == result[1] )
      return result;
    result += 8;
  }
  return nullptr;
}
