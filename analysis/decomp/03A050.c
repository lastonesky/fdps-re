// sub_3A050  @0x3A050-0x3A111
// Hex-Rays decompilation, verbatim.
void __spoils<> sub_3A050()
{
  int i; // [esp+0h] [ebp-8h]
  int v1; // [esp+4h] [ebp-4h]

  if ( dword_69DA0 == 0 )
  {
    dword_69DA0 = 2;
    for ( i = 0; i < dword_60150; ++i )
    {
      v1 = sub_2CFA0(a1: i);
      if ( *(_BYTE *)(v1 + 6) == 0 && (*(_BYTE *)(v1 + 5) & 1) == 0 )
        dword_69DA0 = 0;
    }
    if ( dword_69CF4 == 16 || dword_69CF4 == 21 )
    {
      if ( sub_109B0(a1: 3) != 0 )
        dword_69DA0 = 1;
    }
    else if ( sub_109B0(a1: 0) != 0 )
    {
      dword_69DA0 = 1;
    }
  }
}
