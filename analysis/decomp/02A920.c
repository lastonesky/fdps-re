// sub_2A920  @0x2A920-0x2ABCD
// Hex-Rays decompilation, verbatim.
int sub_2A920()
{
  int v0; // eax
  int v2; // [esp+0h] [ebp-50h] BYREF
  int v3; // [esp+4h] [ebp-4Ch]
  int v4; // [esp+8h] [ebp-48h]
  int v5; // [esp+Ch] [ebp-44h]
  int v6; // [esp+10h] [ebp-40h]
  int v7; // [esp+14h] [ebp-3Ch]
  int v8; // [esp+18h] [ebp-38h]
  _DWORD *v9; // [esp+1Ch] [ebp-34h]
  int v10; // [esp+20h] [ebp-30h]
  _DWORD v11[3]; // [esp+24h] [ebp-2Ch] BYREF
  _DWORD v12[3]; // [esp+30h] [ebp-20h] BYREF
  int v13; // [esp+3Ch] [ebp-14h]
  int v14; // [esp+40h] [ebp-10h]
  int v15; // [esp+44h] [ebp-Ch]
  int v16; // [esp+48h] [ebp-8h]
  int i; // [esp+4Ch] [ebp-4h]

  v12[0] = &dword_653F0;
  v12[2] = &byte_643F0;
  v13 = malloc(a1: 64000);
  memmove(a1: v13, a2: 655360, a3: 64000);
  v16 = sub_2A110(a1: aMiscVfs, a2: aGameoverSaf);
  v2 = malloc(a1: &loc_16480);
  v3 = 368;
  v4 = 248;
  v5 = 24;
  v6 = 24;
  v7 = v16;
  v11[0] = 1;
  v11[1] = 0;
  v11[2] = v16;
  do
  {
    sub_2F080(a1: v13, a2: 320, a3: v2 + 8856, a4: 368, a5: 320, a6: 200);
    v9 = nullptr;
    v10 = 0;
    v8 = v11[0];
    sub_14140(a1: &v2, a2: 1);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v2 + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v15 == dword_69D64 )
      ;
    v15 = dword_69D64;
    v14 = sub_14540(a1: v11, a2: 0);
  }
  while ( v14 == 0 );
  for ( i = 0; i < 16; ++i )
  {
    sub_2FDA0(
      a1: v13,
      a2: 320,
      a3: v2 + 8856,
      a4: 368,
      a5: 320,
      a6: 200,
      a7: &dword_653F0,
      a8: &byte_643F0,
      a9: 111,
      a10: i);
    v12[1] = 16 - i;
    v9 = v12;
    v10 = 9;
    v8 = 0;
    sub_14140(a1: &v2, a2: 1);
    v9 = nullptr;
    v10 = 0;
    v8 = 31;
    sub_14140(a1: &v2, a2: 1);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v2 + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v15 == dword_69D64 )
      ;
    v15 = dword_69D64;
  }
  free(a1: v2);
  free(a1: v16);
  v0 = free(a1: v13);
  sub_56523(a1: v0);
  return sub_56510(a1: v2, a2: v3, a3: v4);
}
