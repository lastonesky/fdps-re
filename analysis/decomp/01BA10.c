// sub_1BA10  @0x1BA10-0x1C242
// Hex-Rays decompilation, verbatim.
int sub_1BA10()
{
  _DWORD v1[3]; // [esp+0h] [ebp-90h] BYREF
  int v2; // [esp+Ch] [ebp-84h]
  int v3; // [esp+10h] [ebp-80h]
  int v4; // [esp+14h] [ebp-7Ch]
  int v5; // [esp+18h] [ebp-78h]
  int **v6; // [esp+1Ch] [ebp-74h]
  int v7; // [esp+20h] [ebp-70h]
  char v8[20]; // [esp+24h] [ebp-6Ch] BYREF
  int *v9; // [esp+38h] [ebp-58h] BYREF
  int v10; // [esp+3Ch] [ebp-54h]
  char *v11; // [esp+40h] [ebp-50h]
  _DWORD v12[2]; // [esp+44h] [ebp-4Ch] BYREF
  int v13; // [esp+4Ch] [ebp-44h]
  _DWORD v14[2]; // [esp+50h] [ebp-40h] BYREF
  int v15; // [esp+58h] [ebp-38h]
  int j; // [esp+5Ch] [ebp-34h]
  int v17; // [esp+60h] [ebp-30h]
  int i; // [esp+64h] [ebp-2Ch]
  int v19; // [esp+68h] [ebp-28h]
  int v20; // [esp+6Ch] [ebp-24h]
  int v21; // [esp+70h] [ebp-20h]
  int v22; // [esp+74h] [ebp-1Ch]
  int v23; // [esp+78h] [ebp-18h]
  int v24; // [esp+7Ch] [ebp-14h]
  int v25; // [esp+80h] [ebp-10h]
  int v26; // [esp+84h] [ebp-Ch]
  int v27; // [esp+88h] [ebp-8h]
  int v28; // [esp+8Ch] [ebp-4h]

  v17 = 0;
  sub_30960(a1: 1);
  if ( dword_69CF4 == 29 )
    v17 = 32;
  else
    v17 = 25;
  memset(a1: 655360, a2: 0, a3: 64000);
  v28 = fopen(a1: &aNfmer1Tmp[1], a2: aRb);
  fread(a1: &dword_653F0, a2: 1, a3: 18432, a4: v28);
  fclose(a1: v28);
  v28 = fopen(a1: &aNnfmer2Tmp[2], a2: aRb);
  fread(a1: &byte_643F0, a2: 1, a3: 4096, a4: v28);
  v9 = &dword_653F0;
  v11 = &byte_643F0;
  fclose(a1: v28);
  sub_22F10(a1: dword_643E4, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  for ( i = 0; i <= dword_64114; ++i )
  {
    if ( dword_69CF4 == 26 && i == 3 )
      i = 4;
    if ( i == dword_64114 )
    {
      v27 = 12;
    }
    else
    {
      v19 = sub_23920(a1: i);
      v27 = *(unsigned __int8 *)(v19 + 7);
    }
    sprintf(a1: v8, a2: "Stand%03d.saf", v27);
    v25 = sub_2A110(a1: aFightVfs, a2: v8);
    v15 = v25;
    sub_14540(a1: v14, a2: 1);
    sprintf(a1: v8, a2: "Act%03d.saf", v27);
    v22 = sub_2A110(a1: aFigactVfs, a2: v8);
    v13 = v22;
    sub_14540(a1: v12, a2: 1);
    v26 = sub_140E0(a1: v22, a2: 0);
    v21 = *(unsigned __int8 *)(v26 + 4);
    sprintf(a1: v8, a2: "Back%02d.saf", 3 * i);
    v23 = sub_2A110(a1: aBackgrndVfs, a2: v8);
    v1[0] = malloc(a1: &loc_16480);
    v1[1] = 368;
    v1[2] = 248;
    v6 = nullptr;
    v7 = 0;
    v2 = 24;
    v3 = 24;
    for ( j = 8; j >= 0; --j )
    {
      memset(a1: v1[0], a2: 0, a3: &loc_16480);
      v4 = v23;
      v5 = 0;
      v2 = 24;
      v3 = 20 * j + 24;
      sub_14140(a1: v1, a2: 0);
      sub_14540(a1: v14, a2: 0);
      v4 = v15;
      v5 = v14[0];
      v2 = 15 * j + 24;
      v3 = 24;
      sub_14140(a1: v1, a2: 0);
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v1[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
      while ( v20 == dword_69D64 )
        ;
      v20 = dword_69D64;
    }
    v2 = 24;
    v3 = 24;
    for ( j = 0; j < 50; ++j )
    {
      memset(a1: v1[0], a2: 0, a3: &loc_16480);
      v5 = 0;
      v4 = v23;
      sub_14140(a1: v1, a2: 0);
      v4 = v15;
      v5 = v14[0];
      sub_14540(a1: v14, a2: 0);
      sub_14140(a1: v1, a2: 0);
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v1[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
      while ( v20 == dword_69D64 )
        ;
      v20 = dword_69D64;
    }
    v24 = 0;
    while ( v24 == 0 )
    {
      memset(a1: v1[0], a2: 0, a3: &loc_16480);
      v5 = 0;
      v4 = v23;
      sub_14140(a1: v1, a2: 0);
      v4 = v13;
      v5 = v12[0];
      v24 = sub_14540(a1: v12, a2: 0);
      sub_14140(a1: v1, a2: 0);
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v1[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
      while ( v20 == dword_69D64 )
        ;
      v20 = dword_69D64;
    }
    for ( j = 0; j <= 250; ++j )
    {
      memset(a1: v1[0], a2: 0, a3: &loc_16480);
      if ( j < 8 )
      {
        v10 = 2 * j;
        v6 = &v9;
        v7 = 9;
        v5 = 0;
        v4 = v23;
        sub_14140(a1: v1, a2: 0);
      }
      v7 = 0;
      v4 = v15;
      v5 = v14[0];
      sub_14540(a1: v14, a2: 0);
      sub_14140(a1: v1, a2: 0);
      sub_1FF30(a1: dword_60124, a2: i + v17, a3: v1[0] + 9592, a4: 368, a5: 208, a6: 0, a7: 109);
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v1[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
      while ( v20 == dword_69D64 )
        ;
      v20 = dword_69D64;
    }
    for ( j = 0; j <= 8; ++j )
    {
      memset(a1: v1[0], a2: 0, a3: &loc_16480);
      v10 = 2 * j;
      v6 = &v9;
      v7 = 9;
      v4 = v15;
      v5 = v14[0];
      sub_14540(a1: v14, a2: 0);
      sub_14140(a1: v1, a2: 0);
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v1[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
      while ( v20 == dword_69D64 )
        ;
      v20 = dword_69D64;
    }
    free(a1: v23);
    free(a1: v22);
    free(a1: v25);
  }
  free(a1: v1[0]);
  sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  v28 = fopen(a1: &aNnnmer1Tmp[3], a2: aRb);
  fread(a1: &dword_653F0, a2: 1, a3: 18432, a4: v28);
  fclose(a1: v28);
  v28 = fopen(a1: &aNnnmer2Tmp[3], a2: aRb);
  fread(a1: &byte_643F0, a2: 1, a3: 4096, a4: v28);
  fclose(a1: v28);
  return sub_30CB0(a1: &aTanend[3]);
}
