// sub_2E3D0  @0x2E3D0-0x2E49E
// Hex-Rays decompilation, verbatim.
_WORD *sub_2E3D0()
{
  _WORD *v1; // [esp+0h] [ebp-10h]
  int v2; // [esp+4h] [ebp-Ch]
  int i; // [esp+8h] [ebp-8h]

  v2 = *(__int16 *)(dword_69C20[0] + 11);
  v1 = (_WORD *)malloc(a1: 576 * v2 + 6);
  if ( v1 == nullptr )
  {
    printf(a1: "Out of memory at rease shape !!!\n");
    exit(status: 1);
  }
  *v1 = 24;
  v1[1] = 24;
  v1[2] = v2;
  memset(a1: v1 + 3, a2: 0, a3: 576 * v2);
  for ( i = 0; i < v2; ++i )
    sub_2D930(a1: dword_69C20[0], a2: i, a3: (int)v1, a4: 24, a5: 6, a6: 24 * i, a7: 0, a8: 0);
  return v1;
}
