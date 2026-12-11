// sub_3C28C  @0x3C28C-0x3C316
// Hex-Rays decompilation, verbatim.
int __cdecl sub_3C28C(char a1)
{
  int v1; // eax
  _WORD v3[12]; // [esp+0h] [ebp-1Ch] BYREF
  char v4[4]; // [esp+18h] [ebp-4h] BYREF

  v4[0] = a1;
  v3[0] = 24;
  LOBYTE(v3[1]) = 12;
  HIBYTE(v3[6]) = 0;
  *(_DWORD *)&v3[7] = dword_69DA8;
  v3[9] = 1;
  memcpy(a1: dword_69DE8, a2: v3, a3: 24);
  v1 = memcpy(a1: dword_69DA4, a2: v4, a3: 1);
  sub_3B8ED(a1: v1);
  memcpy(a1: v3, a2: dword_69DE8, a3: sizeof(v3));
  word_69E20 = *(_WORD *)((char *)&v3[1] + 1);
  return *(_DWORD *)((char *)&v3[1] + 1);
}
