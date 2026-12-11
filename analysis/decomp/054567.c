// sub_54567  @0x54567-0x54593
// Hex-Rays decompilation, verbatim.
int __cdecl sub_54567(int a1)
{
  char *v1; // edi
  unsigned int v3; // [esp-Ch] [ebp-18h]

  v1 = *(char **)(a1 + 80);
  v3 = *(_DWORD *)(a1 + 76);
  memset(v1, 0, v3 & 3);
  memset(&v1[v3 & 3], 0, 4 * (v3 >> 2));
  return 0;
}
