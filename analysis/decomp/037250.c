// sub_37250  @0x37250-0x37367
// Hex-Rays decompilation, verbatim.
void sub_37250()
{
  int v0; // eax
  int v1; // [esp+0h] [ebp-44h]
  int j; // [esp+4h] [ebp-40h]
  int i; // [esp+24h] [ebp-20h]
  int v4; // [esp+3Ch] [ebp-8h]

  if ( byte_640E8 == 0 )
  {
    byte_640E8 = 1;
    sub_21620(a1: (int)aIcon73Dat, a2: aIcon73Dat);
    v0 = sub_2CFA0(a1: 19);
    *(_BYTE *)(v0 + 53) = 21;
    *(_BYTE *)(v0 + 54) = 4;
    for ( i = 15; i <= 18; ++i )
    {
      v4 = sub_2CFA0(a1: i);
      *(_BYTE *)(v4 + 52) = *(_BYTE *)(v4 + 52) & 0xF0 | 4;
    }
    for ( j = 19; j <= 19; ++j )
    {
      v1 = sub_2CFA0(a1: j);
      *(_BYTE *)(v1 + 52) &= 0xF0u;
    }
  }
}
