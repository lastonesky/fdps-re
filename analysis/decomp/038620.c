// sub_38620  @0x38620-0x386B7
// Hex-Rays decompilation, verbatim.
int __cdecl sub_38620(int a1)
{
  int result; // eax

  result = *(unsigned __int8 *)(sub_2CFA0(a1) + 8);
  if ( result == 1 )
  {
    result = sub_25210(a1);
    if ( result != 8 )
    {
      *(_BYTE *)(sub_2CFA0(a1: 11) + 5) = 0;
      sub_1FF30(a1: dword_60124, a2: 18, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      result = sub_25CF0(a1, a2: 186);
    }
  }
  dword_69DA0 = 2;
  return result;
}
