// sub_207F0  @0x207F0-0x20A35
// Hex-Rays decompilation, verbatim.
int sub_207F0()
{
  _DWORD v1[6]; // [esp+0h] [ebp-30h]
  int v2; // [esp+18h] [ebp-18h]
  int v3; // [esp+1Ch] [ebp-14h]
  int v4; // [esp+20h] [ebp-10h]
  int i; // [esp+24h] [ebp-Ch]
  int v6; // [esp+28h] [ebp-8h]
  int v7; // [esp+2Ch] [ebp-4h]

  qmemcpy(v1, dword_1FD38, sizeof(v1));
  v3 = malloc(a1: 86400);
  sub_2BCF0(a1: v3);
  v2 = malloc(a1: 64000);
  memset(a1: v2, a2: 0, a3: 64000);
  sub_2F080(a1: v3 + 8664, a2: 360, a3: v2 + 1284, a4: 320, a5: 312, a6: 192);
  v4 = malloc(a1: 64000);
  free(a1: v3);
  v7 = malloc(a1: 22046);
  memset(a1: v7, a2: 0, a3: 22046);
  sub_2D930(a1: dword_643B4, a2: 0, a3: v7, a4: 302, a5: 0, a6: 0, a7: 0, a8: 0);
  for ( i = 5; i >= 0; --i )
  {
    memmove(a1: v4, a2: v2, a3: 64000);
    v6 = 200 - v1[i];
    if ( v6 > 73 )
      v6 = 73;
    sub_2FFC0(
      a1: v7,
      a2: 302,
      a3: v4 + 320 * v1[i] + 9,
      a4: 320,
      a5: v4 + 320 * v1[i] + 9,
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
    memmove(a1: 655360, a2: v4, a3: 64000);
  }
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  while ( (inp(a1: 986) & 8) != 0 )
    ;
  memmove(a1: 655360, a2: v2, a3: 64000);
  free(a1: v4);
  free(a1: v2);
  return free(a1: v7);
}
