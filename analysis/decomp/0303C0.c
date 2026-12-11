// sub_303C0  @0x303C0-0x304CA
// Hex-Rays decompilation, verbatim.
int __cdecl sub_303C0(int a1, int a2, int a3)
{
  int i; // [esp+0h] [ebp-8h]

  if ( byte_69D71 == 0 || byte_69D70 == 0 )
    return -1;
  for ( i = 0; i < 8 && sub_3F26E(a1: dword_69D30[i]) == 4; ++i )
    ;
  if ( i == 8 )
    return -1;
  sub_3EC6B(a1: dword_69D30[i]);
  sub_3EDDE(a1: dword_69D30[i], a2: a1, a3: a2);
  sub_3F1F8(a1: dword_69D30[i], a2: a3);
  sub_3F096(a1: dword_69D30[i], a2: dword_69D58);
  sub_3EEE2(a1: dword_69D30[i]);
  return i;
}
