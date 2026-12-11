// sub_36E50  @0x36E50-0x36EDA
// Hex-Rays decompilation, verbatim.
void sub_36E50()
{
  int i; // [esp+18h] [ebp-8h]
  int v1; // [esp+1Ch] [ebp-4h]

  if ( byte_640E8 == 0 )
  {
    byte_640E8 = 1;
    for ( i = 6; i <= 34; ++i )
    {
      v1 = sub_2CFA0(a1: i);
      *(_BYTE *)(v1 + 52) &= 0xF0u;
    }
  }
}
