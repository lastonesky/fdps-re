// sub_161A0  @0x161A0-0x161F0
// Hex-Rays decompilation, verbatim.
int __cdecl sub_161A0(int a1, int a2, int a3)
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  result = sub_2A1C0(a1: aOpwinWav);
  for ( i = 23; i > 0; i -= 4 )
    result = sub_15850(a1, a2, a3: i, a4: a3);
  return result;
}
