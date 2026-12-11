// sub_16830  @0x16830-0x168C9
// Hex-Rays decompilation, verbatim.
int sub_16830()
{
  _DWORD *v1; // [esp+0h] [ebp-14h]
  int v2; // [esp+8h] [ebp-Ch]
  int v3; // [esp+Ch] [ebp-8h]

  v1 = sub_39820(a1: (int)aMiscVfs);
  v2 = sub_39940(a1: aStatusCel, a2: (int)v1);
  v3 = malloc(a1: 64000);
  free(a1: v1);
  sub_5664B(a1: *(_DWORD *)(v2 + 15) + v2, a2: v3, a3: 320, a4: 200, a5: 320, a6: 0, a7: 0);
  free(a1: v2);
  return v3;
}
