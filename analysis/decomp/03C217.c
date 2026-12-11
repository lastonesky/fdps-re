// sub_3C217  @0x3C217-0x3C26F
// Hex-Rays decompilation, verbatim.
int sub_3C217()
{
  int v0; // eax
  _BYTE v2[13]; // [esp+0h] [ebp-10h] BYREF

  v2[0] = 13;
  v2[1] = 0;
  v2[2] = -123;
  v0 = memcpy(a1: dword_69DE8, a2: v2, a3: 13);
  sub_3B8ED(a1: v0);
  memcpy(a1: v2, a2: dword_69DE8, a3: sizeof(v2));
  word_69E20 = *(_WORD *)&v2[3];
  return *(_DWORD *)&v2[3];
}
