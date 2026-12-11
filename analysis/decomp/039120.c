// sub_39120  @0x39120-0x391A6
// Hex-Rays decompilation, verbatim.
void __spoils<> sub_39120()
{
  int v0; // [esp+0h] [ebp-4h]
  int i; // [esp+18h] [ebp+14h]

  v0 = 0;
  if ( byte_640EA == 0 )
  {
    for ( i = 0; i < 7; ++i )
    {
      if ( sub_109B0(a1: i + 80) == 0 )
        v0 = 1;
    }
    if ( v0 == 0 )
    {
      sub_1FF30(a1: dword_60124, a2: 23, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      byte_640EA = 1;
    }
  }
}
