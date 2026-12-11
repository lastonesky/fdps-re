// sub_1EAD0  @0x1EAD0-0x1ECC0
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1EAD0(int a1)
{
  int v2; // [esp+0h] [ebp-14h]
  int v3; // [esp+4h] [ebp-10h]
  int v4; // [esp+8h] [ebp-Ch]
  int i; // [esp+Ch] [ebp-8h]
  int j; // [esp+Ch] [ebp-8h]
  int v7; // [esp+10h] [ebp-4h]

  v3 = sub_2A110(a1: aMiscVfs, a2: a1);
  v2 = malloc(a1: 64000);
  v4 = malloc(a1: 64000);
  memmove(a1: v2, a2: 655360, a3: 64000);
  memmove(a1: v4, a2: 655360, a3: 64000);
  for ( i = 1; i < 6; ++i )
  {
    sub_2FDA0(a1: v2, a2: 320, a3: 655360, a4: 320, a5: 320, a6: 200, a7: &dword_653F0, a8: &byte_643F0, a9: 0, a10: i);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    while ( v7 == dword_69D64 )
      ;
    v7 = dword_69D64;
  }
  memmove(a1: v2, a2: 655360, a3: 64000);
  if ( strcmp(a1, a2: aPlyphaseSaf_0) == 0 )
    sub_1E810(a1: v2);
  sub_1ECC0(a1: v3, a2: v2);
  free(a1: v2);
  for ( j = 5; j > 0; --j )
  {
    sub_2FDA0(a1: v4, a2: 320, a3: 655360, a4: 320, a5: 320, a6: 200, a7: &dword_653F0, a8: &byte_643F0, a9: 0, a10: j);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    while ( v7 == dword_69D64 )
      ;
    v7 = dword_69D64;
  }
  free(a1: v3);
  return free(a1: v4);
}
