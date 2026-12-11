// sub_391B0  @0x391B0-0x392B1
// Hex-Rays decompilation, verbatim.
void sub_391B0()
{
  int j; // [esp+18h] [ebp-Ch]
  int v1; // [esp+1Ch] [ebp-8h]
  int v2; // [esp+20h] [ebp-4h]
  int i; // [esp+38h] [ebp+14h]

  v2 = 0;
  if ( byte_640EA == 0 )
  {
    for ( i = 0; i < 4; ++i )
    {
      if ( sub_109B0(a1: i + 13) == 0 )
        v2 = 1;
    }
    if ( v2 == 0 )
    {
      sub_1FF30(a1: dword_60124, a2: 20, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 1, a3: 0);
      for ( j = 12; j <= 12; ++j )
      {
        v1 = sub_2CFA0(a1: j);
        *(_BYTE *)(v1 + 52) = *(_BYTE *)(v1 + 52) & 0xF0 | 0xB;
      }
      byte_640EA = 1;
    }
  }
}
