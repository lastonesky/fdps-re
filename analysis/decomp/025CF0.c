// sub_25CF0  @0x25CF0-0x25D6B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_25CF0(int a1, char a2)
{
  int v3; // [esp+0h] [ebp-10h]
  int i; // [esp+8h] [ebp-8h]

  v3 = sub_2CFA0(a1);
  for ( i = 0; ; ++i )
  {
    if ( i >= 8 )
      return -1;
    if ( (*(_BYTE *)(v3 + 2 * i + 10) & 0x80) != 0 )
      break;
  }
  *(_BYTE *)(v3 + 2 * i + 10) = 0;
  *(_BYTE *)(v3 + 2 * i + 11) = a2;
  return 1;
}
