// sub_16120  @0x16120-0x1619C
// Hex-Rays decompilation, verbatim.
int __cdecl sub_16120(int a1, int a2, int a3)
{
  int i; // [esp+0h] [ebp-4h]

  sub_2A1C0(a1: aOpwinWav);
  for ( i = 1; i < 24; i += 4 )
    sub_15850(a1, a2, a3: i, a4: a3);
  sub_15850(a1, a2, a3: 24, a4: a3);
  return sub_15850(a1, a2, a3: 25, a4: a3);
}
