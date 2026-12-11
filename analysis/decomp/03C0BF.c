// sub_3C0BF  @0x3C0BF-0x3C16A
// Hex-Rays decompilation, verbatim.
void sub_3C0BF()
{
  int v0; // eax
  _WORD v1[13]; // [esp+0h] [ebp-24h] BYREF
  _BYTE v2[5]; // [esp+1Ch] [ebp-8h] BYREF

  v1[0] = 26;
  LOBYTE(v1[1]) = 3;
  *(_DWORD *)&v1[11] = 0;
  v1[10] = 0;
  HIBYTE(v1[6]) = 0;
  *(_DWORD *)&v1[7] = dword_69DA8;
  v1[9] = 5;
  v2[0] = 6;
  memcpy(a1: dword_69DE8, a2: v1, a3: 26);
  v0 = memcpy(a1: dword_69DA4, a2: v2, a3: 5);
  sub_3B8ED(a1: v0);
  memcpy(a1: v1, a2: dword_69DE8, a3: sizeof(v1));
  memcpy(a1: v2, a2: dword_69DA4, a3: sizeof(v2));
  dword_69E1C = *(_DWORD *)&v2[1];
  JUMPOUT(0x3BE2A);
}
