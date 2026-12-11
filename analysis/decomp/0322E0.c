// sub_322E0  @0x322E0-0x32472
// Hex-Rays decompilation, verbatim.
int __cdecl sub_322E0(int a1, char a2)
{
  int v3; // [esp+4h] [ebp-28h]
  int i; // [esp+8h] [ebp-24h]
  int v5; // [esp+10h] [ebp-1Ch]
  int v6; // [esp+14h] [ebp-18h]
  int v7; // [esp+28h] [ebp-4h]

  if ( dword_60120 != 0 )
    free(a1: dword_60120);
  dword_60120 = 0;
  v3 = malloc(a1: 64000);
  for ( i = 0; i <= 8; ++i )
  {
    if ( a2 != 0 )
      v7 = 8 - i;
    else
      v7 = i;
    memmove(a1: v3, a2: a1, a3: 64000);
    v6 = 312 * v7 / 8;
    if ( v6 == 0 )
      v6 = 4;
    v5 = 76 * v7 / 8;
    if ( v5 == 0 )
      v5 = 2;
    sub_2D930(
      a1: dword_69D84,
      a2: 0,
      a3: v3,
      a4: 320,
      a5: -136 * v7 / 8 + 140,
      a6: 41 * v7 / 8 + 80,
      a7: (v5 << 16) + v6,
      a8: 4);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    memmove(a1: 655360, a2: v3, a3: 64000);
  }
  return free(a1: v3);
}
