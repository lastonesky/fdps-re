// sub_3BD15  @0x3BD15-0x3BE38
// Hex-Rays decompilation, verbatim.
int sub_3BD15()
{
  _WORD v1[13]; // [esp+0h] [ebp-24h] BYREF
  _BYTE v2[7]; // [esp+1Ch] [ebp-8h] BYREF

  v1[0] = 26;
  LOBYTE(v1[1]) = 3;
  HIBYTE(v1[6]) = 0;
  v1[10] = 0;
  *(_DWORD *)&v1[11] = 0;
  *(_DWORD *)&v1[7] = dword_69DA8;
  v1[9] = 7;
  memset(a1: v2, a2: 0, a3: sizeof(v2));
  v2[0] = 10;
  memcpy(a1: dword_69DE8, a2: v1, a3: 26);
  memcpy(a1: dword_69DA4, a2: v2, a3: 7);
  memcpy(a1: v2, a2: dword_69DA4, a3: sizeof(v2));
  sub_3B8ED();
  memcpy(a1: v2, a2: dword_69DA4, a3: sizeof(v2));
  memcpy(a1: v1, a2: dword_69DE8, a3: sizeof(v1));
  memcpy(a1: &unk_69E16, a2: &v2[1], a3: 6);
  byte_69E06 = v2[1];
  byte_69E07 = v2[2];
  sub_3B9AF(a1: *(int *)&v2[3], a2: &unk_69E08, a3: &unk_69E09, a4: &unk_69E0A);
  dword_69E0B = sub_3B9E8(a1: *(int *)&v2[3]);
  word_69E20 = *(_WORD *)((char *)&v1[1] + 1);
  return *(_DWORD *)((char *)&v1[1] + 1);
}
