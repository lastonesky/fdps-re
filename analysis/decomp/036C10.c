// sub_36C10  @0x36C10-0x36C7F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_36C10(int a1)
{
  int result; // eax

  result = sub_2CFA0(a1);
  if ( byte_640E9 == 0 && *(_BYTE *)(result + 6) != 0 )
  {
    byte_640E9 = 1;
    sub_1FF30(a1: dword_60124, a2: 22, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    return sub_23800(a1: 2, a2: 14, a3: 0);
  }
  return result;
}
