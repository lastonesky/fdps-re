// sub_380F0  @0x380F0-0x3816A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_380F0(int a1)
{
  int result; // eax

  result = sub_2CFA0(a1);
  if ( byte_640E8 == 0 )
  {
    result = *(unsigned __int8 *)(result + 6);
    if ( result == 2 )
    {
      sub_23800(a1: dword_69CF4, a2: 1, a3: 0);
      result = sub_1FF30(a1: dword_60124, a2: 20, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      byte_640E8 = 1;
    }
  }
  return result;
}
