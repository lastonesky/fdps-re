// sub_39B80  @0x39B80-0x39BD7
// Hex-Rays decompilation, verbatim.
int sub_39B80()
{
  int i; // [esp+0h] [ebp-8h]
  int v2; // [esp+4h] [ebp-4h]

  for ( i = 0; i < dword_60150; ++i )
  {
    v2 = sub_2CFA0(a1: i);
    if ( *(_BYTE *)(v2 + 6) == 0 )
      *(_WORD *)(v2 + 64) = 0;
  }
  return sub_1D690();
}
