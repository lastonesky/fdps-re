// sub_320E0  @0x320E0-0x3214F
// Hex-Rays decompilation, verbatim.
unsigned int __cdecl sub_320E0(int a1, int a2)
{
  int i; // [esp+0h] [ebp-4h]

  for ( i = 0; i < 3; ++i )
    sub_15B80(a1: a1 + 25 * i, a2, a3: i + 52);
  return sub_17520(a1: a1 + 4 * a2 + 19, a2, a3: dword_643B8, a4: 8, a5: 0);
}
