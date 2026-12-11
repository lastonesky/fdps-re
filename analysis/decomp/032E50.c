// sub_32E50  @0x32E50-0x32F9B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_32E50(int a1, int a2, int a3, int a4)
{
  int v5; // [esp+0h] [ebp-8h]
  unsigned int v6; // [esp+4h] [ebp-4h]

  v5 = malloc(a1: 23712);
  sub_2D930(a1: dword_69D84, a2: 0, a3: v5, a4: 312, a5: 0, a6: 0, a7: 0, a8: 0);
  sub_2D930(a1: dword_643A8, a2: 2, a3: v5, a4: 312, a5: a2, a6: 20, a7: 0, a8: 0);
  sub_2F120(a1: a1 + 312 * a3, a2: 312, a3: v5, a4: 312, a5: 312, a6: 67);
  v6 = (dword_69D64 / 5u) & 1;
  if ( a4 != 0 )
    sub_15B80(a1: v5 + 1710, a2: 312, a3: v6 + 68);
  if ( a4 + 3 < dword_64114 )
    sub_15B80(a1: v5 + 20118, a2: 312, a3: v6 + 70);
  sub_15BD0();
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  while ( (inp(a1: 986) & 8) != 0 )
    ;
  sub_2F080(a1: v5 + 941, a2: 312, a3: 695368, a4: 320, a5: 304, a6: 67);
  return free(a1: v5);
}
