// sub_48BF0  @0x48BF0-0x48C9B
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_48BF0(_DWORD *a1)
{
  _DWORD *v1; // edx
  int i; // eax
  _DWORD *v3; // eax
  _DWORD *result; // eax

  v1 = a1;
  for ( i = 0; i < 16; ++i )
  {
    v1[36] = i;
    ++v1;
  }
  memset((int)a1, a2: (int)(a1 + 52), a3: -1, a4: 1088);
  v3 = a1;
  do
  {
    ++v3;
    v3[31] = -1;
  }
  while ( v3 != a1 + 4 );
  result = a1;
  do
  {
    ++result;
    result[324] = -1;
  }
  while ( result != a1 + 32 );
  a1[324] = 0;
  a1[11] = 0;
  a1[22] = 0;
  a1[23] = -1;
  a1[26] = 0;
  a1[25] = 0;
  a1[24] = 4;
  a1[27] = 8000000;
  a1[12] = 0;
  a1[10] = 1;
  return result;
}
