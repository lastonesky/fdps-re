// sub_47010  @0x47010-0x47035
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_47010(_DWORD *a1, int a2, int a3)
{
  _DWORD *result; // eax

  result = a1;
  if ( a1 != nullptr )
  {
    a1[3] = 0;
    a1[5] = 0;
    a1[2] = a2;
    a1[4] = a3;
  }
  return result;
}
