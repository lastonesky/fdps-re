// sub_17730  @0x17730-0x177B3
// Hex-Rays decompilation, verbatim.
int __cdecl sub_17730(int a1, int a2, int a3, int a4)
{
  int result; // eax

  result = 936 * a3;
  if ( a4 > 0 )
    result = sub_2F120(a1: 936 * a3 + dword_643B0, a2: 117, a3: a1, a4: a2, a5: a4, a6: 8);
  if ( a4 < 0 )
    a4 = 0;
  if ( a4 < 117 )
    return sub_2F120(a1: a4 + dword_643B0, a2: 117, a3: a4 + a1, a4: a2, a5: 117 - a4, a6: 8);
  return result;
}
