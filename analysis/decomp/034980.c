// sub_34980  @0x34980-0x35025
// Hex-Rays decompilation, verbatim.
int __cdecl sub_34980(int a1, int a2)
{
  char v3[40]; // [esp+0h] [ebp-D0h] BYREF
  _DWORD v4[5]; // [esp+28h] [ebp-A8h] BYREF
  int v5; // [esp+3Ch] [ebp-94h]
  int v6; // [esp+40h] [ebp-90h]
  int v7; // [esp+44h] [ebp-8Ch]
  int v8; // [esp+48h] [ebp-88h]
  _BYTE v9[28]; // [esp+4Ch] [ebp-84h]
  char v10[20]; // [esp+68h] [ebp-68h] BYREF
  _DWORD v11[3]; // [esp+7Ch] [ebp-54h] BYREF
  _DWORD v12[3]; // [esp+88h] [ebp-48h] BYREF
  _DWORD v13[3]; // [esp+94h] [ebp-3Ch] BYREF
  int v14; // [esp+A0h] [ebp-30h]
  unsigned __int8 *v15; // [esp+A4h] [ebp-2Ch]
  int v16; // [esp+A8h] [ebp-28h]
  int i; // [esp+ACh] [ebp-24h]
  int v18; // [esp+B0h] [ebp-20h]
  int v19; // [esp+B4h] [ebp-1Ch]
  _BYTE *v20; // [esp+B8h] [ebp-18h]
  int v21; // [esp+BCh] [ebp-14h]
  int v22; // [esp+C0h] [ebp-10h]
  int v23; // [esp+C4h] [ebp-Ch]
  int v24; // [esp+C8h] [ebp-8h]
  int v25; // [esp+CCh] [ebp-4h]

  v19 = 0;
  qmemcpy(v9, "", 24);
  v9[24] = 0;
  qmemcpy(v3, "magic0gg.saf", sizeof(v3));
  v23 = fopen(a1: aFmer1Tmp_1, a2: &unk_61F30);
  fread(a1: &dword_653F0, a2: 1, a3: 18432, a4: v23);
  fclose(a1: v23);
  v23 = fopen(a1: aFmer2Tmp_1, a2: &unk_61F30);
  fread(a1: &byte_643F0, a2: 1, a3: 4096, a4: v23);
  fclose(a1: v23);
  v20 = (_BYTE *)sub_2CFA0(a1);
  v16 = (unsigned __int8)v20[8];
  v15 = (unsigned __int8 *)(3 * a2 + sub_18C20(a1: (unsigned __int8)v20[8]));
  v24 = *v15;
  v25 = v15[1];
  v20[7] = v24;
  v20[32] = v25;
  sprintf(a1: v10, a2: "Stand%03d.saf", v16);
  v21 = sub_2A110(a1: aFightVfs, a2: v10);
  v12[2] = v21;
  sub_14540(a1: v12, a2: 1);
  sprintf(a1: v10, a2: "Stand%03d.saf", v24);
  v22 = sub_2A110(a1: aFightVfs, a2: v10);
  v13[2] = v22;
  sub_14540(a1: v13, a2: 1);
  v14 = sub_2A110(a1: aMiscVfs, a2: &v3[20 * (unsigned __int8)v9[v25]]);
  v11[2] = v14;
  sub_14540(a1: v11, a2: 1);
  memset(a1: 655360, a2: 0, a3: 64000);
  sub_22F10(a1: dword_643E4, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  v4[0] = malloc(a1: &loc_16480);
  v4[1] = 368;
  v4[2] = 248;
  v7 = 0;
  v8 = 0;
  v4[3] = 24;
  v4[4] = 24;
  for ( i = 0; i < 25; ++i )
  {
    memset(a1: v4[0], a2: 0, a3: &loc_16480);
    v5 = v21;
    v6 = v12[0];
    sub_14140(a1: v4, a2: 0);
    sub_14540(a1: v12, a2: 0);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v4[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v18 == dword_69D64 )
      ;
    v18 = dword_69D64;
  }
  while ( v6 < 30 )
  {
    memset(a1: v4[0], a2: 0, a3: &loc_16480);
    v5 = v21;
    v6 = v12[0];
    sub_14140(a1: v4, a2: 1);
    sub_14540(a1: v12, a2: 0);
    v5 = v14;
    v6 = v11[0];
    sub_14140(a1: v4, a2: 1);
    sub_14540(a1: v11, a2: 0);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v4[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v18 == dword_69D64 )
      ;
    v18 = dword_69D64;
  }
  while ( v19 == 0 )
  {
    memset(a1: v4[0], a2: 0, a3: &loc_16480);
    v5 = v22;
    v6 = v13[0];
    sub_14140(a1: v4, a2: 1);
    sub_14540(a1: v13, a2: 0);
    v5 = v14;
    v6 = v11[0];
    sub_14140(a1: v4, a2: 1);
    v19 = sub_14540(a1: v11, a2: 0);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v4[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v18 == dword_69D64 )
      ;
    v18 = dword_69D64;
  }
  for ( i = 0; i < 25; ++i )
  {
    memset(a1: v4[0], a2: 0, a3: &loc_16480);
    v5 = v22;
    v6 = v13[0];
    sub_14140(a1: v4, a2: 0);
    sub_14540(a1: v13, a2: 0);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v4[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v18 == dword_69D64 )
      ;
    v18 = dword_69D64;
  }
  free(a1: v4[0]);
  free(a1: v21);
  free(a1: v22);
  free(a1: v14);
  sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  v23 = fopen(a1: aMer1Tmp_1, a2: &unk_61F30);
  fread(a1: &dword_653F0, a2: 1, a3: 18432, a4: v23);
  fclose(a1: v23);
  v23 = fopen(a1: aMer2Tmp_1, a2: &unk_61F30);
  fread(a1: &byte_643F0, a2: 1, a3: 4096, a4: v23);
  return fclose(a1: v23);
}
