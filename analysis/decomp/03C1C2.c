// sub_3C1C2  @0x3C1C2-0x3C217
// Hex-Rays decompilation, verbatim.
int __cdecl sub_3C1C2(int a1, int a2)
{
  int v3; // eax
  _WORD v4[11]; // [esp+0h] [ebp-18h] BYREF

  v4[0] = 22;
  LOBYTE(v4[1]) = -124;
  HIBYTE(v4[6]) = 0;
  *(_DWORD *)&v4[7] = a1;
  *(_DWORD *)&v4[9] = a2 - a1;
  v3 = memcpy(a1: dword_69DE8, a2: v4, a3: 22);
  sub_3B8ED(a1: v3);
  memcpy(a1: v4, a2: dword_69DE8, a3: sizeof(v4));
  word_69E20 = *(_WORD *)((char *)&v4[1] + 1);
  return *(_DWORD *)((char *)&v4[1] + 1);
}
