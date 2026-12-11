// sub_25210  @0x25210-0x2527F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_25210(int a1)
{
  int v2; // [esp+0h] [ebp-14h]
  int i; // [esp+8h] [ebp-Ch]
  int v4; // [esp+Ch] [ebp-8h]

  v4 = 0;
  v2 = sub_2CFA0(a1);
  for ( i = 0; i < 8; ++i )
  {
    if ( (*(_BYTE *)(v2 + 2 * i + 10) & 0x80) == 0 )
      ++v4;
  }
  return v4;
}
