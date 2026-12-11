// sub_3A8A0  @0x3A8A0-0x3A985
// Hex-Rays decompilation, verbatim.
int sub_3A8A0()
{
  int result; // eax

  if ( byte_640E8 == 0 )
    return sub_3A050();
  if ( sub_109B0(a1: 4) != 0 || (result = sub_109B0(a1: 53)) != 0 )
  {
    if ( sub_109B0(a1: 4) != 0 )
    {
      result = sub_1FF30(a1: dword_60124, a2: 22, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    }
    else
    {
      sub_1FF30(a1: dword_60124, a2: 23, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      result = sub_25210(a1: 4);
      if ( result != 8 )
      {
        sub_1FF30(a1: dword_60124, a2: 24, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
        result = sub_25CF0(a1: 4, a2: 165);
      }
    }
    dword_69DA0 = 2;
  }
  return result;
}
