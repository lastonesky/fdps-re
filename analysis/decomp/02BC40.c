// sub_2BC40  @0x2BC40-0x2BCEF
// Hex-Rays decompilation, verbatim.
int sub_2BC40()
{
  int v1; // [esp+0h] [ebp-4h]

  v1 = malloc(a1: 86400);
  sub_2BCF0(a1: v1);
  sub_2DA80(a1: v1);
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  sub_2E840();
  while ( (inp(a1: 986) & 8) != 0 )
    ;
  sub_2F080(a1: v1 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
  while ( dword_69D10 == dword_69D64 )
    ;
  dword_69D10 = dword_69D64;
  return free(a1: v1);
}
