// sub_20C30  @0x20C30-0x20E5D
// Hex-Rays decompilation, verbatim.
int sub_20C30()
{
  _DWORD v1[9]; // [esp+0h] [ebp-30h] BYREF
  int v2; // [esp+24h] [ebp-Ch]
  int i; // [esp+28h] [ebp-8h]
  int v4; // [esp+2Ch] [ebp-4h]

  v2 = sub_2A110(a1: aMiscVfs, a2: aChapterSaf);
  v4 = sub_2A110(a1: aMiscVfs, a2: aChapterPal);
  memset(a1: 655360, a2: 0, a3: 64000);
  v1[0] = malloc(a1: &loc_16480);
  v1[1] = 368;
  v1[2] = 248;
  v1[7] = 0;
  v1[8] = 0;
  v1[3] = 24;
  v1[4] = 24;
  v1[6] = dword_69CF4;
  v1[5] = v2;
  sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: -64, a5: -64, a6: -64);
  sub_14140(a1: v1, a2: 0);
  sub_2F080(a1: v1[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
  for ( i = 16; i >= 0; --i )
  {
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    sub_22F10(a1: v4, a2: 0, a3: 255, a4: -4 * i, a5: -4 * i, a6: -4 * i);
    j___delay(a1: 80);
  }
  j___delay(a1: 1000);
  for ( i = 1; i <= 16; ++i )
  {
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    sub_22F10(a1: v4, a2: 0, a3: 255, a4: -4 * i, a5: -4 * i, a6: -4 * i);
    j___delay(a1: 80);
  }
  memset(a1: 655360, a2: 0, a3: 64000);
  sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  free(a1: v2);
  free(a1: v4);
  return free(a1: v1[0]);
}
