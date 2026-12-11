// sub_2DDC0  @0x2DDC0-0x2DE4A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2DDC0(int a1, int a2, int a3)
{
  int result; // eax

  sub_2B790(a1, a2);
  result = byte_69D08 & 0x60;
  if ( (byte_69D08 & 0x60) == 0 && word_69D06 != 0 )
  {
    result = *(unsigned __int8 *)(2 * word_69D06 + dword_6013C + 50);
    if ( *(unsigned __int8 *)(2 * word_69D06 + dword_6013C + 49) != 255 )
    {
      result = *(unsigned __int8 *)(2 * word_69D06 + dword_6013C + 50);
      if ( result == a3 )
      {
        result = *(unsigned __int8 *)(2 * word_69D06 + dword_6013C + 49);
        dword_69D90 = result;
      }
    }
  }
  return result;
}
