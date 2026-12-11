// sub_1A4A0  @0x1A4A0-0x1BA0B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1A4A0(int a1, int a2, int a3, unsigned __int8 *a4)
{
  unsigned __int8 *v5; // eax
  int v6; // eax
  int v7; // eax
  _DWORD v8[40]; // [esp+0h] [ebp-26Ch]
  _DWORD v9[40]; // [esp+A0h] [ebp-1CCh]
  _DWORD v10[3]; // [esp+140h] [ebp-12Ch] BYREF
  int v11; // [esp+14Ch] [ebp-120h]
  int v12; // [esp+150h] [ebp-11Ch]
  int v13; // [esp+154h] [ebp-118h]
  int v14; // [esp+158h] [ebp-114h]
  _DWORD *v15; // [esp+15Ch] [ebp-110h]
  int v16; // [esp+160h] [ebp-10Ch]
  _DWORD v17[6]; // [esp+164h] [ebp-108h]
  _DWORD v18[6]; // [esp+17Ch] [ebp-F0h]
  char v19[16]; // [esp+194h] [ebp-D8h] BYREF
  _DWORD v20[2]; // [esp+1A4h] [ebp-C8h] BYREF
  int v21; // [esp+1ACh] [ebp-C0h]
  _BYTE v22[8]; // [esp+1B0h] [ebp-BCh] BYREF
  int v23; // [esp+1B8h] [ebp-B4h]
  _DWORD v24[2]; // [esp+1BCh] [ebp-B0h] BYREF
  int v25; // [esp+1C4h] [ebp-A8h]
  _DWORD v26[2]; // [esp+1C8h] [ebp-A4h] BYREF
  int v27; // [esp+1D0h] [ebp-9Ch]
  _DWORD v28[2]; // [esp+1D4h] [ebp-98h] BYREF
  int v29; // [esp+1DCh] [ebp-90h]
  _DWORD v30[3]; // [esp+1E0h] [ebp-8Ch] BYREF
  int v31; // [esp+1ECh] [ebp-80h]
  int v32; // [esp+1F0h] [ebp-7Ch]
  int v33; // [esp+1F4h] [ebp-78h]
  int v34; // [esp+1F8h] [ebp-74h]
  int v35; // [esp+1FCh] [ebp-70h]
  int v36; // [esp+200h] [ebp-6Ch]
  unsigned __int8 *v37; // [esp+204h] [ebp-68h]
  int v38; // [esp+208h] [ebp-64h]
  int v39; // [esp+20Ch] [ebp-60h]
  int v40; // [esp+210h] [ebp-5Ch]
  int v41; // [esp+214h] [ebp-58h]
  int v42; // [esp+218h] [ebp-54h]
  int v43; // [esp+21Ch] [ebp-50h]
  int j; // [esp+220h] [ebp-4Ch]
  int v45; // [esp+224h] [ebp-48h]
  char *v46; // [esp+228h] [ebp-44h]
  int v47; // [esp+22Ch] [ebp-40h]
  int v48; // [esp+230h] [ebp-3Ch]
  int v49; // [esp+234h] [ebp-38h]
  int v50; // [esp+238h] [ebp-34h]
  int v51; // [esp+23Ch] [ebp-30h]
  int v52; // [esp+240h] [ebp-2Ch]
  int v53; // [esp+244h] [ebp-28h]
  int v54; // [esp+248h] [ebp-24h]
  int v55; // [esp+24Ch] [ebp-20h]
  int v56; // [esp+250h] [ebp-1Ch]
  int v57; // [esp+254h] [ebp-18h]
  int v58; // [esp+258h] [ebp-14h]
  int v59; // [esp+25Ch] [ebp-10h]
  int i; // [esp+260h] [ebp-Ch]
  int v61; // [esp+264h] [ebp-8h] BYREF
  _BOOL1 v62; // [esp+268h] [ebp-4h]

  v59 = 0;
  v43 = 0;
  v47 = 0;
  qmemcpy(v17, &dword_18C80, sizeof(v17));
  qmemcpy(v18, &dword_18C98, sizeof(v18));
  qmemcpy(v8, dword_18CB0, sizeof(v8));
  if ( a2 >= 14 && a2 <= 22 || a2 == 10 || a2 == 11 || a2 == 24 || a2 == 33 )
    return sub_288C0(a1, a2, a3, a4);
  v30[0] = &dword_653F0;
  v30[2] = &byte_643F0;
  v54 = fopen(a1: &aNfmer1Tmp[1], a2: aRb);
  fread(a1: &dword_653F0, a2: 1, a3: 18432, a4: v54);
  fclose(a1: v54);
  v54 = fopen(a1: &aNnfmer2Tmp[2], a2: aRb);
  fread(a1: &byte_643F0, a2: 1, a3: 4096, a4: v54);
  fclose(a1: v54);
  dword_64004 = sub_2A110(a1: aMiscVfs, a2: &aNnfigbarCel[2]);
  dword_64000 = malloc(a1: 2500);
  for ( i = 0; i < 4; ++i )
    sub_2D930(a1: dword_64004, a2: i + 4, a3: dword_64000, a4: 125, a5: 0, a6: 5 * i, a7: 0, a8: 0);
  v5 = (unsigned __int8 *)sub_2CFA0(a1);
  v37 = v5;
  v58 = v5[7];
  if ( v5[6] != 0 )
    v50 = 1;
  else
    v50 = -1;
  HIWORD(v6) = HIWORD(v37);
  if ( v37[6] != 0 )
    LOWORD(v6) = word_61704;
  else
    LOWORD(v6) = word_61708;
  v61 = v6;
  sprintf(a1: v19, a2: "%sB%02d.saf", (const char *)&v61, a2);
  v53 = sub_2A110(a1: aMiscVfs, a2: v19);
  sprintf(a1: v19, a2: "%sL%02d.saf", (const char *)&v61, a2);
  v55 = sub_2A110(a1: aMiscVfs, a2: v19);
  sprintf(a1: v19, a2: "%sE%02d.saf", (const char *)&v61, a2);
  v56 = sub_2A110(a1: aMiscVfs, a2: v19);
  if ( a2 >= 26 && a2 <= 31 || a2 >= 33 && a2 <= 36 || a2 >= 38 && a2 <= 39 || a2 == 13 )
  {
    sprintf(a1: v19, a2: "%sS%02d.saf", (const char *)&v61, a2);
    v59 = sub_2A110(a1: aMiscVfs, a2: v19);
    v21 = v59;
    sub_14540(a1: v20, a2: 1);
  }
  sprintf(a1: v19, a2: "Stand%03d.saf", v58);
  v35 = sub_2A110(a1: aFightVfs, a2: v19);
  v23 = v35;
  sub_14540(a1: v22, a2: 1);
  sprintf(a1: v19, a2: "Magic%03d.saf", v58);
  v34 = sub_2A110(a1: aFightVfs, a2: v19);
  v27 = v34;
  sub_14540(a1: v26, a2: 1);
  sub_2B790(a1: *v37, a2: v37[1]);
  if ( byte_69D0B != 0 )
    --byte_69D0B;
  sprintf(a1: v19, a2: "Back%02d.saf", (unsigned __int8)byte_69D0B);
  v52 = sub_2A110(a1: aBackgrndVfs, a2: v19);
  for ( i = 0; i < a3; ++i )
  {
    v38 = sub_2CFA0(a1: a4[i]);
    sprintf(a1: v19, a2: "Stand%03d.saf", *(unsigned __int8 *)(v38 + 7));
    v7 = sub_2A110(a1: aFightVfs, a2: v19);
    v9[i] = v7;
  }
  v25 = v9[0];
  sub_14540(a1: v24, a2: 1);
  sub_22F10(a1: dword_643E4, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  sub_194C0(a1, a2: *a4, a3: 0, a4: v22, a5: v24, a6: v52);
  v36 = sub_140E0(a1: v55, a2: 0);
  v51 = *(unsigned __int8 *)(v36 + 4);
  v36 = sub_140E0(a1: v34, a2: 0);
  v39 = *(unsigned __int8 *)(v36 + 4);
  v10[0] = malloc(a1: &loc_16480);
  v10[1] = 368;
  v10[2] = 248;
  v15 = nullptr;
  v16 = 0;
  v11 = 24;
  v12 = 24;
  while ( v26[0] != v39 )
  {
    memset(a1: v10[0], a2: 0, a3: &loc_16480);
    v14 = 0;
    v13 = v52;
    sub_14140(a1: v10, a2: 0);
    v13 = v25;
    v14 = v24[0];
    sub_14140(a1: v10, a2: 0);
    v13 = v27;
    v14 = v26[0];
    sub_14140(a1: v10, a2: 1);
    sub_14540(a1: v24, a2: 0);
    sub_14540(a1: v26, a2: 2);
    sub_192F0(a1: v10[0], a2: 368, a3: a1);
    sub_192F0(a1: v10[0], a2: 368, a3: *a4);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v10[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v40 == dword_69D64 )
      ;
    v40 = dword_69D64;
  }
  v29 = v53;
  sub_14540(a1: v28, a2: 1);
  v41 = 0;
  while ( v41 == 0 )
  {
    memset(a1: v10[0], a2: 0, a3: &loc_16480);
    v14 = 0;
    v13 = v52;
    sub_14140(a1: v10, a2: 0);
    v13 = v25;
    v14 = v24[0];
    sub_14140(a1: v10, a2: 0);
    v13 = v27;
    v14 = v26[0];
    sub_14140(a1: v10, a2: 1);
    v13 = v29;
    v14 = v28[0];
    sub_14140(a1: v10, a2: 1);
    sub_14540(a1: v24, a2: 0);
    sub_14540(a1: v26, a2: 2);
    v41 = sub_14540(a1: v28, a2: 0);
    sub_192F0(a1: v10[0], a2: 368, a3: a1);
    sub_192F0(a1: v10[0], a2: 368, a3: *a4);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v10[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v40 == dword_69D64 )
      ;
    v40 = dword_69D64;
  }
  sub_28590(a1, a2);
  v42 = sub_144D0(a1: v55);
  for ( i = 0; i < v42; ++i )
  {
    v36 = sub_140E0(a1: v55, a2: i);
    if ( *(_BYTE *)(v36 + 5) != 0 )
      ++v43;
  }
  if ( v43 == 0 )
  {
    printf(a1: "ERROR: No Hit Point !!!\n");
    exit(status: 1);
  }
  v29 = v55;
  sub_14540(a1: v28, a2: 1);
  for ( i = 0; i < a3; ++i )
  {
    j = 0;
    v45 = -1;
    v57 = sub_2CFA0(a1: a4[i]);
    v48 = *(__int16 *)(v57 + 64);
    v62 = sub_282F0(a1, a2: a4[i], a3: a2) == 0;
    v49 = *(__int16 *)(v57 + 64);
    *(_WORD *)(v57 + 64) = v48;
    if ( a2 == 13 && !v62 )
      sub_28EB0(a1: a4[i]);
    while ( j < v43 )
    {
      v47 = (v47 + 1) % 8;
      if ( v28[1] == 0 )
      {
        v36 = sub_140E0(a1: v55, a2: v28[0]);
        if ( *(_BYTE *)(v36 + 5) != 0 )
        {
          ++j;
          if ( !v62 )
          {
            v45 = 5;
            *(_WORD *)(v57 + 64) = v48 - j * (v48 - v49) / v43;
          }
        }
      }
      memset(a1: v10[0], a2: 0, a3: &loc_16480);
      v14 = 0;
      v13 = v52;
      sub_14140(a1: v10, a2: 0);
      if ( v59 != 0 )
      {
        v13 = v21;
        v14 = v20[0];
        sub_14140(a1: v10, a2: 0);
        sub_14540(a1: v20, a2: 0);
      }
      if ( v45 == -1 )
      {
        v11 = 24;
        v12 = 24;
      }
      else
      {
        v11 = 24 - v50 * v17[v45];
        v12 = 24 - v50 * v18[v45];
      }
      v46 = (char *)&loc_2FFFE + 256 * v8[a2] + v47 + 2;
      v15 = v46;
      v13 = v25;
      v14 = v24[0];
      if ( v62 )
        v16 = 0;
      else
        v16 = 3;
      sub_14140(a1: v10, a2: 0);
      v15 = nullptr;
      v16 = 0;
      v11 = 24;
      v12 = 24;
      v13 = v27;
      v14 = v26[0];
      sub_14140(a1: v10, a2: 1);
      v13 = v29;
      v14 = v28[0];
      sub_14140(a1: v10, a2: 1);
      sub_192F0(a1: v10[0], a2: 368, a3: a1);
      sub_192F0(a1: v10[0], a2: 368, a3: a4[i]);
      sub_14540(a1: v24, a2: 0);
      sub_14540(a1: v26, a2: 2);
      if ( sub_14540(a1: v28, a2: 0) != 0 )
        v28[0] = v51;
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v10[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
      while ( v40 == dword_69D64 )
        ;
      v40 = dword_69D64;
      if ( v45 != -1 )
        --v45;
    }
    if ( a3 - 1 != i )
    {
      v33 = v25;
      v31 = v24[0];
      v32 = v24[1];
      v25 = v9[i + 1];
      sub_14540(a1: v24, a2: 1);
      for ( j = 15; j >= 0; --j )
      {
        memset(a1: v10[0], a2: 0, a3: &loc_16480);
        v11 = 24;
        v14 = 0;
        v13 = v52;
        sub_192F0(a1: v10[0], a2: 368, a3: a1);
        sub_192F0(a1: v10[0], a2: 368, a3: *a4);
        sub_14140(a1: v10, a2: 0);
        if ( v59 != 0 )
        {
          v13 = v21;
          v14 = v20[0];
          sub_14140(a1: v10, a2: 0);
          sub_14540(a1: v20, a2: 0);
        }
        v30[1] = 16 - j;
        v15 = v30;
        v16 = 9;
        v11 = 24;
        v13 = v33;
        v14 = v31;
        sub_14140(a1: v10, a2: 0);
        v15 = nullptr;
        v16 = 0;
        v11 = 24 - v50 * 14 * j;
        v13 = v25;
        v14 = v24[0];
        sub_14140(a1: v10, a2: 0);
        v11 = 24;
        v13 = v29;
        v14 = v28[0];
        sub_14140(a1: v10, a2: 1);
        v13 = v27;
        v14 = v26[0];
        sub_14140(a1: v10, a2: 1);
        sub_14540(a1: v24, a2: 0);
        sub_14540(a1: v26, a2: 2);
        if ( sub_14540(a1: v28, a2: 0) != 0 )
          v28[0] = v51;
        sub_192F0(a1: v10[0], a2: 368, a3: a1);
        sub_192F0(a1: v10[0], a2: 368, a3: a4[i]);
        while ( (inp(a1: 986) & 8) == 0 )
          ;
        while ( (inp(a1: 986) & 8) != 0 )
          ;
        sub_2F080(a1: v10[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
        while ( v40 == dword_69D64 )
          ;
        v40 = dword_69D64;
      }
    }
  }
  v41 = 0;
  while ( v41 == 0 )
  {
    memset(a1: v10[0], a2: 0, a3: &loc_16480);
    v14 = 0;
    v13 = v52;
    sub_14140(a1: v10, a2: 0);
    if ( v59 != 0 )
    {
      v13 = v21;
      v14 = v20[0];
      sub_14140(a1: v10, a2: 0);
      sub_14540(a1: v20, a2: 0);
    }
    v13 = v25;
    v14 = v24[0];
    sub_14140(a1: v10, a2: 0);
    v13 = v27;
    v14 = v26[0];
    sub_14140(a1: v10, a2: 1);
    v13 = v29;
    v14 = v28[0];
    sub_14140(a1: v10, a2: 1);
    sub_14540(a1: v24, a2: 0);
    sub_14540(a1: v26, a2: 2);
    v41 = sub_14540(a1: v28, a2: 0);
    sub_192F0(a1: v10[0], a2: 368, a3: a1);
    sub_192F0(a1: v10[0], a2: 368, a3: a4[a3 - 1]);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v10[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v40 == dword_69D64 )
      ;
    v40 = dword_69D64;
  }
  v41 = 0;
  v29 = v56;
  sub_14540(a1: v28, a2: 1);
  while ( v41 == 0 )
  {
    memset(a1: v10[0], a2: 0, a3: &loc_16480);
    v14 = 0;
    v13 = v52;
    sub_14140(a1: v10, a2: 0);
    v13 = v25;
    v14 = v24[0];
    sub_14140(a1: v10, a2: 0);
    v13 = v27;
    v14 = v26[0];
    sub_14140(a1: v10, a2: 1);
    v13 = v29;
    v14 = v28[0];
    sub_14140(a1: v10, a2: 1);
    sub_14540(a1: v24, a2: 0);
    sub_14540(a1: v26, a2: 2);
    v41 = sub_14540(a1: v28, a2: 0);
    sub_192F0(a1: v10[0], a2: 368, a3: a1);
    sub_192F0(a1: v10[0], a2: 368, a3: a4[a3 - 1]);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v10[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v40 == dword_69D64 )
      ;
    v40 = dword_69D64;
  }
  free(a1: v52);
  free(a1: v35);
  free(a1: dword_64004);
  free(a1: dword_64000);
  free(a1: v34);
  free(a1: v10[0]);
  free(a1: v53);
  free(a1: v55);
  free(a1: v56);
  if ( v59 != 0 )
    free(a1: v59);
  for ( i = 0; i < a3; ++i )
    free(a1: v9[i]);
  memset(a1: 655360, a2: 0, a3: 64000);
  sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  v54 = fopen(a1: &aNnnmer1Tmp[3], a2: aRb);
  fread(a1: &dword_653F0, a2: 1, a3: 18432, a4: v54);
  fclose(a1: v54);
  v54 = fopen(a1: &aNnnmer2Tmp[3], a2: aRb);
  fread(a1: &byte_643F0, a2: 1, a3: 4096, a4: v54);
  return fclose(a1: v54);
}
