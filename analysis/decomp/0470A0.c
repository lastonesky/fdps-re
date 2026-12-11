// sub_470A0  @0x470A0-0x470BE
// Hex-Rays decompilation, verbatim.
int *__cdecl sub_470A0(int a1, int a2)
{
  int *result; // eax

  result = (int *)a1;
  if ( a1 != 0 && a2 != *(_DWORD *)(a1 + 64) )
  {
    *(_DWORD *)(a1 + 64) = a2;
    return sub_45CC0(a1);
  }
  return result;
}
