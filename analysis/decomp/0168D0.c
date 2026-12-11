// sub_168D0  @0x168D0-0x16A85
// Hex-Rays decompilation, verbatim.
char __cdecl sub_168D0(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h]
  int j; // [esp+4h] [ebp-4h]

  sub_2A1C0(a1: aOpwin1Wav);
  v3 = malloc(a1: 86400);
  if ( byte_60070 != 0 )
  {
    sub_2F080(a1: dword_63FB4 + 1284, a2: 320, a3: v3 + 8664, a4: 360, a5: 312, a6: 192);
    memmove(a1: a2, a2: dword_63FB4, a3: 64000);
  }
  else
  {
    sub_2BCF0(a1: v3);
    memset(a1: a2, a2: 0, a3: 64000);
    sub_2F080(a1: v3 + 8664, a2: 360, a3: a2 + 1284, a4: 320, a5: 312, a6: 192);
  }
  for ( i = 5; i >= 0; --i )
    sub_16E70(a1: a2, a2: a1, a3: i);
  if ( byte_60070 != 0 )
  {
    memmove(a1: 655360, a2: dword_63FB4, a3: 64000);
  }
  else
  {
    sub_2BC40();
    memset(a1: 655360, a2: 0, a3: 1280);
    memset(a1: 718080, a2: 0, a3: 1280);
    for ( j = 0; j < 320; ++j )
    {
      memset(a1: 320 * j + 655360, a2: 0, a3: 4);
      memset(a1: 320 * j + 655676, a2: 0, a3: 4);
    }
  }
  free(a1: v3);
  byte_60159 = byte_63FB8;
  return byte_63FB8;
}
