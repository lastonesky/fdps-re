// sub_3BE38  @0x3BE38-0x3BF11
// Hex-Rays decompilation, verbatim.
char __cdecl sub_3BE38(__int16 a1)
{
  _WORD v2[13]; // [esp+0h] [ebp-24h] BYREF
  _WORD v3[4]; // [esp+1Ch] [ebp-8h] BYREF

  v2[0] = 26;
  LOBYTE(v2[1]) = 3;
  *(_DWORD *)&v2[11] = 0;
  v2[10] = 0;
  HIBYTE(v2[6]) = 0;
  *(_DWORD *)&v2[7] = dword_69DA8;
  v2[9] = 7;
  LOBYTE(v3[0]) = 11;
  HIBYTE(v3[0]) = a1;
  memcpy(a1: dword_69DE8, a2: v2, a3: 26);
  memcpy(a1: dword_69DA4, a2: v3, a3: 7);
  sub_3B8ED();
  memcpy(a1: v2, a2: dword_69DE8, a3: sizeof(v2));
  memcpy(a1: v3, a2: dword_69DA4, a3: 7);
  word_69E20 = *(_WORD *)((char *)&v2[1] + 1);
  dword_69E01 = sub_3B9E8(a1: *(int *)&v3[1]);
  word_69DFF = a1;
  byte_69E05 = v3[3] & 0xD0;
  return v3[3] & 0xD0;
}
