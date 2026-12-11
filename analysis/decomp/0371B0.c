// sub_371B0  @0x371B0-0x3724D
// Hex-Rays decompilation, verbatim.
int sub_371B0()
{
  int i; // [esp+18h] [ebp-8h]
  int v2; // [esp+1Ch] [ebp-4h]

  for ( i = 19; i <= 19; ++i )
  {
    v2 = sub_2CFA0(a1: i);
    *(_BYTE *)(v2 + 52) = *(_BYTE *)(v2 + 52) & 0xF0 | 4;
  }
  return sub_1FF30(a1: dword_60124, a2: 15, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
}
