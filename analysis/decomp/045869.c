// sub_45869  @0x45869-0x45896
// Hex-Rays decompilation, verbatim.
int __fastcall sub_45869(int a1)
{
  int i; // esi

  for ( i = 15; i >= 0; --i )
  {
    a1 = dword_69EB0[i];
    if ( a1 != 0 )
      sub_3E768(a1, a2: dword_69EB0[i]);
  }
  sub_3E52E(a1);
  return sub_447F2();
}
