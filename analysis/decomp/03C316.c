// sub_3C316  @0x3C316-0x3C3A6
// Hex-Rays decompilation, verbatim.
void __cdecl sub_3C316(_BYTE *a1)
{
  int v1; // eax
  _WORD v2[13]; // [esp+0h] [ebp-1Ch] BYREF

  v2[0] = 26;
  LOBYTE(v2[1]) = 3;
  *(_DWORD *)&v2[11] = 0;
  v2[10] = 0;
  HIBYTE(v2[6]) = 0;
  *(_DWORD *)&v2[7] = dword_69DA8;
  v2[9] = 6;
  *a1 = 12;
  memcpy(a1: dword_69DE8, a2: v2, a3: 26);
  v1 = memcpy(a1: dword_69DA4, a2: a1, a3: 11);
  sub_3B8ED(a1: v1);
  memcpy(a1: v2, a2: dword_69DE8, a3: sizeof(v2));
  JUMPOUT(0x3C300);
}
