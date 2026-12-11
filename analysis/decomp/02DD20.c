// sub_2DD20  @0x2DD20-0x2DDBD
// Hex-Rays decompilation, verbatim.
int __fastcall sub_2DD20(int a1)
{
  int v1; // edx
  int v3; // [esp+0h] [ebp-Ch]
  int v4; // [esp+4h] [ebp-8h]
  int v5; // [esp+8h] [ebp-4h]

  v1 = rand(a1) % 1024 + 1;
  v4 = malloc(a1: v1);
  v5 = 80 * (dword_60150 + 1);
  v3 = malloc(a1: v5);
  memmove(a1: v3, a2: dword_69CD8, a3: v5);
  memset(a1: dword_69CD8, a2: 0, a3: v5 - 80);
  free(a1: dword_69CD8);
  free(a1: v4);
  dword_69CD8 = v3;
  return v3;
}
