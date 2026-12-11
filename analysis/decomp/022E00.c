// sub_22E00  @0x22E00-0x22F10
// Hex-Rays decompilation, verbatim.
int __cdecl sub_22E00(const char *a1, int **a2, int a3)
{
  int v4; // [esp+0h] [ebp-10h]
  int v5; // [esp+8h] [ebp-8h]
  int v6; // [esp+Ch] [ebp-4h]

  if ( *a2 != nullptr )
    free(a1: *a2);
  v6 = fopen(a1, a2: &aRb_2[1]);
  if ( v6 == 0 )
  {
    printf(a1: "\n\n File not found %s!!! \a\n", a1);
    exit(status: 1);
  }
  *a2 = (int *)malloc(a1: 8);
  fseek(a1: v6, a2: 4 * a3 + 6, a3: 0);
  fread(a1: *a2, a2: 1, a3: 8, a4: v6);
  v4 = **a2;
  v5 = (*a2)[1] - v4;
  free(a1: *a2);
  *a2 = (int *)malloc(a1: v5);
  fseek(a1: v6, a2: v4, a3: 0);
  fread(a1: *a2, a2: 1, a3: v5, a4: v6);
  return fclose(a1: v6);
}
