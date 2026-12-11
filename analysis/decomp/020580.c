// sub_20580  @0x20580-0x207E7
// Hex-Rays decompilation, verbatim.
int __cdecl sub_20580(int a1)
{
  int result; // eax
  _DWORD v2[6]; // [esp+0h] [ebp-2Ch]
  int v3; // [esp+18h] [ebp-14h]
  int v4; // [esp+1Ch] [ebp-10h]
  int i; // [esp+20h] [ebp-Ch]
  int v6; // [esp+24h] [ebp-8h]
  int v7; // [esp+28h] [ebp-4h]

  qmemcpy(v2, dword_1FD20, sizeof(v2));
  v3 = malloc(a1: 64000);
  v7 = malloc(a1: 64000);
  v4 = malloc(a1: 22046);
  memmove(a1: v7, a2: 655360, a3: 64000);
  memset(a1: v4, a2: 0, a3: 22046);
  sub_2D930(a1: dword_643B4, a2: 0, a3: v4, a4: 302, a5: 0, a6: 0, a7: 0, a8: 0);
  for ( i = 0; i < 6; ++i )
  {
    memmove(a1: v3, a2: v7, a3: 64000);
    v6 = 200 - v2[i];
    if ( v6 > 73 )
      v6 = 73;
    sub_2FFC0(
      a1: v4,
      a2: 302,
      a3: v3 + 320 * v2[i] + 9,
      a4: 320,
      a5: v3 + 320 * v2[i] + 9,
      a6: 320,
      a7: 302,
      a8: v6,
      a9: dword_653F0,
      a10: byte_643F0,
      a11: 2 * i + 5);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    memmove(a1: 655360, a2: v3, a3: 64000);
  }
  memmove(a1: v3, a2: v7, a3: 64000);
  sub_2D930(a1: dword_643B4, a2: 0, a3: v3, a4: 320, a5: 9, a6: 120, a7: 0, a8: 0);
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  while ( (inp(a1: 986) & 8) != 0 )
    ;
  memmove(a1: 655360, a2: v3, a3: 64000);
  free(a1: v3);
  free(a1: v7);
  result = free(a1: v4);
  if ( a1 >= 0 )
  {
    sub_177C0(a1: 684172, a2: 320, a3: a1);
    return a1;
  }
  else
  {
    if ( dword_60120 != 0 )
      result = free(a1: dword_60120);
    dword_60120 = 0;
  }
  return result;
}
