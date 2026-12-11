// sub_285E0  @0x285E0-0x288B4
// Hex-Rays decompilation, verbatim.
int sub_285E0()
{
  int result; // eax
  int v1; // eax
  _DWORD v2[6]; // [esp+0h] [ebp-50h] BYREF
  int v3; // [esp+18h] [ebp-38h]
  _DWORD *v4; // [esp+1Ch] [ebp-34h]
  int v5; // [esp+20h] [ebp-30h]
  _DWORD v6[3]; // [esp+24h] [ebp-2Ch] BYREF
  _DWORD v7[3]; // [esp+30h] [ebp-20h] BYREF
  int v8; // [esp+3Ch] [ebp-14h]
  int i; // [esp+40h] [ebp-10h]
  int v10; // [esp+44h] [ebp-Ch]
  int v11; // [esp+48h] [ebp-8h]
  int v12; // [esp+4Ch] [ebp-4h]

  v11 = 0;
  v8 = sub_2A110(a1: aMiscVfs, a2: aMag11Saf);
  v6[0] = &dword_653F0;
  v6[2] = &byte_643F0;
  v2[0] = malloc(a1: &loc_16480);
  v2[1] = 368;
  v2[2] = 248;
  v4 = v6;
  v2[3] = 24;
  v2[4] = 24;
  v2[5] = v8;
  v7[2] = v8;
  sub_14540(a1: v7, a2: 1);
  v10 = malloc(a1: 64000);
  memmove(a1: v10, a2: 655360, a3: 64000);
  v5 = 9;
  for ( i = 31; i > 0; --i )
  {
    v6[1] = i / 2;
    sub_2F080(a1: v10, a2: 320, a3: v2[0] + 8856, a4: 368, a5: 320, a6: 200);
    v3 = v7[0];
    sub_14140(a1: v2, a2: 0);
    sub_14540(a1: v7, a2: 0);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v2[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v12 == dword_69D64 )
      ;
    v12 = dword_69D64;
  }
  free(a1: v10);
  while ( v11 == 0 )
  {
    v3 = v7[0];
    memset(a1: v2[0], a2: 0, a3: &loc_16480);
    sub_14140(a1: v2, a2: 0);
    v11 = sub_14540(a1: v7, a2: 0);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v2[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v12 == dword_69D64 )
      ;
    v12 = dword_69D64;
  }
  free(a1: v8);
  free(a1: v2[0]);
  sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: 63, a5: 63, a6: 63);
  result = memset(a1: 655360, a2: 0, a3: 64000);
  for ( i = 5; i >= 0; --i )
  {
    v1 = sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: 10 * i, a5: 10 * i, a6: 10 * i);
    sub_2BC40(a1: v1);
    result = i;
  }
  return result;
}
