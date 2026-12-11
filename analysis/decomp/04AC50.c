// sub_4AC50  @0x4AC50-0x4AC84
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_4AC50(_DWORD *a1, int a2, int a3)
{
  _DWORD *result; // eax
  int v4; // edx

  result = a1;
  if ( a1 != nullptr )
  {
    a1[a2 + 35] = a3 - 1;
    v4 = *a1 + 4 * a3;
    if ( *(_DWORD *)(v4 + 28) == 1 && a1 != *(_DWORD **)(v4 + 92) )
      *(_DWORD *)(v4 + 92) = a1;
  }
  return result;
}
