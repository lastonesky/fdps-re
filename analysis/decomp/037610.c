// sub_37610  @0x37610-0x37660
// Hex-Rays decompilation, verbatim.
int __cdecl sub_37610(int a1)
{
  int result; // eax

  result = sub_2CFA0(a1);
  if ( byte_640E8 == 0 && *(_BYTE *)(result + 6) != 0 )
  {
    byte_640E8 = 1;
    return sub_23800(a1: dword_69CF4, a2: 10, a3: 0);
  }
  return result;
}
