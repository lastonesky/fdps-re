// sub_25C90  @0x25C90-0x25CE4
// Hex-Rays decompilation, verbatim.
int __cdecl sub_25C90(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-4h]

  v3 = sub_2CFA0(a1);
  memmove(a1: v3 + 2 * a2 + 10, a2: v3 + 2 * a2 + 12, a3: 2 * (7 - a2));
  *(_BYTE *)(v3 + 24) = 0x80;
  return v3;
}
