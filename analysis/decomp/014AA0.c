// sub_14AA0  @0x14AA0-0x14E89
// Hex-Rays decompilation, verbatim.
int sub_14AA0()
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
  int v10; // [esp+0h] [ebp-48h] BYREF
  int v11; // [esp+4h] [ebp-44h]
  int v12; // [esp+8h] [ebp-40h]
  int v13; // [esp+Ch] [ebp-3Ch]
  int v14; // [esp+10h] [ebp-38h] BYREF
  int v15; // [esp+14h] [ebp-34h]
  int v16; // [esp+18h] [ebp-30h]
  int v17; // [esp+1Ch] [ebp-2Ch]
  unsigned __int8 *v18; // [esp+20h] [ebp-28h]
  int v19; // [esp+24h] [ebp-24h]
  int v20; // [esp+28h] [ebp-20h]
  int v21; // [esp+2Ch] [ebp-1Ch]
  int v22; // [esp+30h] [ebp-18h]
  int i; // [esp+34h] [ebp-14h]
  int v24; // [esp+38h] [ebp-10h]
  int v25; // [esp+3Ch] [ebp-Ch] BYREF
  int v26; // [esp+40h] [ebp-8h]

  v10 = 22;
  v11 = dword_146D0[1];
  v12 = dword_146D0[2];
  v13 = dword_146D0[3];
  v14 = 0;
  v15 = dword_146E0[1];
  v16 = dword_146E0[2];
  v17 = dword_146E0[3];
  v25 = 0;
  dword_69CD0 = 0;
  byte_60159 = 0;
  while ( 1 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
        sub_16120(a1: &v10, a2: &v14, a3: v25);
        v24 = sub_161F0(a1: &v10, a2: &v14, a3: &v25);
        for ( i = 23; i > 0; i -= 4 )
          sub_15850(a1: &v10, a2: &v14, a3: i, a4: v25);
        v0 = sub_2BC40();
        if ( v24 == -1 )
        {
          dword_69CD0 = 1;
          byte_60159 = 1;
          return 0;
        }
        if ( v25 != 0 )
          break;
        v26 = sub_14E90(a1: v0);
        if ( v26 != -1 )
        {
          dword_69CD0 = 1;
          byte_60159 = 1;
          return v26;
        }
      }
      if ( v25 == 1 )
        break;
      if ( v25 == 2 )
      {
        sub_183C0(a1: v10, a2: v11, a3: v12, a4: v13, a5: v14, a6: v15, a7: v16, a8: v17);
      }
      else if ( v25 == 3 )
      {
        sub_20580(a1: 0);
        v5 = sub_1FF30(a1: dword_643D0, a2: 493, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
        v24 = sub_17980(a1: v5);
        if ( v24 == 0 )
        {
          sub_1FF30(a1: dword_643D0, a2: 494, a3: 709578, a4: 320, a5: 208, a6: 0, a7: 109);
          v6 = j___delay(a1: 300);
          v7 = sub_207F0(a1: v6);
          byte_60159 = 0;
          sub_1E3C0(a1: v7);
          byte_60159 = 1;
          return 0;
        }
        sub_1FF30(a1: dword_643D0, a2: 495, a3: 709578, a4: 320, a5: 208, a6: 0, a7: 109);
        v8 = j___delay(a1: 300);
        sub_207F0(a1: v8);
      }
    }
    sub_20580(a1: 0);
    v1 = sub_1FF30(a1: dword_643D0, a2: 490, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    v24 = sub_17980(a1: v1);
    if ( v24 == 0 )
      break;
    sub_1FF30(a1: dword_643D0, a2: 492, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
    v4 = j___delay(a1: 300);
    sub_207F0(a1: v4);
  }
  sub_1FF30(a1: dword_643D0, a2: 491, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
  v2 = j___delay(a1: 300);
  sub_207F0(a1: v2);
  v21 = dword_69CD4 / 24;
  v22 = dword_69CCC / 24;
  dword_69CD0 = 0;
  byte_60159 = 0;
  for ( i = 0; i < dword_60150; ++i )
  {
    v18 = (unsigned __int8 *)sub_2CFA0(a1: i);
    if ( (v18[5] & 0x85) == 0 && v18[6] == 2 && v18[38] == 0 )
    {
      v19 = *v18;
      v20 = v18[1];
      sub_2D550(a1: 24 * v19, a2: 24 * v20);
      dword_69D90 = 255;
      sub_119E0(a1: v21, a2: v22, a3: i, a4: 1);
      if ( dword_69D90 != 255 )
        funcs_12A33[dword_69D90](a1: i);
      sub_119B0(a1: i);
    }
  }
  v3 = sub_1E3C0(a1: i);
  dword_69CD0 = 1;
  byte_60159 = 1;
  sub_2D8E0(a1: v3);
  return 0;
}
