// sub_14E90  @0x14E90-0x1545F
// Hex-Rays decompilation, verbatim.
int sub_14E90()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v12; // [esp+0h] [ebp-3Ch] BYREF
  int v13; // [esp+4h] [ebp-38h]
  int v14; // [esp+8h] [ebp-34h]
  int v15; // [esp+Ch] [ebp-30h]
  int v16; // [esp+10h] [ebp-2Ch] BYREF
  int v17; // [esp+14h] [ebp-28h]
  int v18; // [esp+18h] [ebp-24h]
  int v19; // [esp+1Ch] [ebp-20h]
  _BYTE *v20; // [esp+20h] [ebp-1Ch]
  _BYTE *v21; // [esp+24h] [ebp-18h]
  int v22; // [esp+28h] [ebp-14h]
  int i; // [esp+2Ch] [ebp-10h]
  int v24; // [esp+30h] [ebp-Ch] BYREF
  int v25; // [esp+34h] [ebp-8h]

  v12 = 23;
  v13 = dword_146F0[1];
  v14 = dword_146F0[2];
  v15 = dword_146F0[3];
  v16 = 0;
  v17 = dword_14700[1];
  v18 = dword_14700[2];
  v19 = dword_14700[3];
  if ( access(a1: aFdeSav, a2: 0) != 0 )
    v18 = 1;
  for ( i = 0; i < dword_60150; ++i )
  {
    v20 = (_BYTE *)sub_2CFA0(a1: i);
    if ( (v20[5] & 1) == 0 && (v20[5] & 0x80) != 0 )
      v17 = 1;
  }
  while ( 1 )
  {
    while ( 1 )
    {
      v24 = 0;
      sub_16120(a1: &v12, a2: &v16, a3: 0);
      v22 = sub_161F0(a1: &v12, a2: &v16, a3: &v24);
      sub_161A0(a1: &v12, a2: &v16, a3: v24);
      sub_2BC40();
      if ( v22 == -1 )
        return -1;
      if ( v24 != 3 )
        break;
      sub_20580(a1: 0);
      v0 = sub_1FF30(a1: dword_643D0, a2: 496, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      v22 = sub_17980(a1: v0);
      if ( v22 == 0 )
      {
        sub_1FF30(a1: dword_643D0, a2: 497, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
        v1 = j___delay(a1: 200);
        sub_207F0(a1: v1);
        byte_643EB = 1;
        return 1;
      }
      sub_1FF30(a1: dword_643D0, a2: 498, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
      v2 = j___delay(a1: 500);
      sub_207F0(a1: v2);
    }
    if ( v24 == 0 )
    {
      sub_17C90(a1: v12, a2: v13, a3: v14, a4: v15, a5: v16, a6: v17, a7: v18, a8: v19);
      return 0;
    }
    if ( v24 == 1 )
      break;
    if ( v24 == 2 )
    {
      sub_20580(a1: 0);
      v7 = sub_1FF30(a1: dword_643D0, a2: 517, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      v22 = sub_17980(a1: v7);
      if ( v22 != 0 )
      {
        sub_1FF30(a1: dword_643D0, a2: 519, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
        v10 = j___delay(a1: 300);
        v9 = sub_207F0(a1: v10);
      }
      else
      {
        sub_1FF30(a1: dword_643D0, a2: 518, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
        v8 = j___delay(a1: 200);
        sub_207F0(a1: v8);
        v9 = sub_23DF0();
      }
      sub_56523(a1: v9);
      return 0;
    }
  }
  sub_20580(a1: 0);
  v3 = sub_1FF30(a1: dword_643D0, a2: 499, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
  v22 = sub_17980(a1: v3);
  if ( v22 != 0 )
  {
    sub_1FF30(a1: dword_643D0, a2: 516, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
    v5 = j___delay(a1: 300);
  }
  else
  {
    v21 = (_BYTE *)malloc(a1: 22987);
    v25 = fopen(a1: aFdeSav, a2: &unk_6157C);
    if ( v25 != 0 )
    {
      fread(a1: v21, a2: 1, a3: 22987, a4: v25);
      sub_56627(a1: v21, a2: 22987);
      fclose(a1: v25);
    }
    else
    {
      v21[15147] = -1;
      v21[17747] = -1;
      v21[20347] = -1;
      v21[22947] = -1;
    }
    memmove(a1: v21, a2: dword_6013C, a3: 2211);
    memmove(a1: v21 + 2211, a2: dword_64108, a3: 2560);
    memmove(a1: v21 + 4771, a2: dword_69CD8, a3: 80 * dword_60150);
    memmove(a1: v21 + 12451, a2: byte_640D8, a3: 32);
    v20 = v21 + 12483;
    v21[12483] = dword_69CE8;
    v20[1] = dword_60150;
    v20[2] = dword_69CF4;
    v20[3] = dword_69CE4 / 24;
    v20[4] = dword_69CE0 / 24;
    v20[5] = dword_69CD4 / 24;
    v20[6] = dword_69CCC / 24;
    v20[7] = 0;
    v20[8] = 0;
    v20[9] = dword_64114;
    *(_DWORD *)(v20 + 10) = dword_643B8;
    v20[14] = byte_60010;
    v20[15] = byte_60158;
    v20[16] = byte_60008;
    v20[17] = byte_69D70;
    v25 = fopen(a1: aFdeSav, a2: &unk_61580);
    v4 = sub_56608(a1: v21, a2: 22987);
    *(_DWORD *)(v21 + 22983) = v4;
    sub_56627(a1: v21, a2: 22987);
    fwrite(a1: v21, a2: 1, a3: 22987, a4: v25);
    fclose(a1: v25);
    free(a1: v21);
    sub_1FF30(a1: dword_643D0, a2: 515, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
    v5 = j___delay(a1: 200);
  }
  v6 = sub_207F0(a1: v5);
  sub_56523(a1: v6);
  return 0;
}
