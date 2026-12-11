// sub_470D0  @0x470D0-0x470EE
// Hex-Rays decompilation, verbatim.
int *__cdecl sub_470D0(int a1, int a2)
{
  int *result; // eax

  result = (int *)a1;
  if ( a1 != 0 && a2 != *(_DWORD *)(a1 + 68) )
  {
    *(_DWORD *)(a1 + 68) = a2;
    return sub_45CC0(a1);
  }
  return result;
}
