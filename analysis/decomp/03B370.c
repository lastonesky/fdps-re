// sub_3B370  @0x3B370-0x3B413
// Hex-Rays decompilation, verbatim.
int sub_3B370()
{
  int result; // eax
  int i; // [esp+0h] [ebp-8h]
  int v2; // [esp+4h] [ebp-4h]

  if ( byte_640E9 != 0 )
  {
    for ( i = 0; i < dword_60150; ++i )
    {
      v2 = sub_2CFA0(a1: i);
      if ( *(unsigned __int8 *)(v2 + 8) <= 0xBu )
      {
        *(_BYTE *)(v2 + 5) = 0;
        *(_WORD *)(v2 + 64) = *(_WORD *)(v2 + 66);
        *(_WORD *)(v2 + 68) = *(_WORD *)(v2 + 70);
      }
    }
  }
  sub_39B80();
  sub_23950();
  sub_21620(a1: (int)&aDawin23Dat[2], a2: &aDawin23Dat[2]);
  result = sub_39BE0();
  dword_69CF4 = 24;
  return result;
}
