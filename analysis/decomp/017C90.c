// sub_17C90  @0x17C90-0x18335
// Hex-Rays decompilation, verbatim.
int sub_17C90()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  int v3; // eax
  int k; // eax
  unsigned int v5; // eax
  _DWORD v7[76]; // [esp+0h] [ebp-268h]
  _DWORD v8[52]; // [esp+130h] [ebp-138h]
  _DWORD v9[4]; // [esp+200h] [ebp-68h]
  _DWORD v10[4]; // [esp+210h] [ebp-58h]
  _DWORD v11[4]; // [esp+220h] [ebp-48h]
  _DWORD v12[4]; // [esp+230h] [ebp-38h]
  int v13; // [esp+240h] [ebp-28h] BYREF
  _DWORD *v14; // [esp+244h] [ebp-24h]
  int j; // [esp+248h] [ebp-20h]
  int v16; // [esp+24Ch] [ebp-1Ch]
  int v17; // [esp+250h] [ebp-18h]
  int v18; // [esp+254h] [ebp-14h]
  int v19; // [esp+258h] [ebp-10h]
  int i; // [esp+25Ch] [ebp-Ch]
  int v21; // [esp+260h] [ebp-8h]
  int v22; // [esp+264h] [ebp-4h]

  qmemcpy(v7, dword_1484C, sizeof(v7));
  v12[0] = 69;
  v12[1] = dword_1497C[1];
  v12[2] = dword_1497C[2];
  v12[3] = 55;
  v11[0] = 117;
  v11[1] = dword_1498C[1];
  v11[2] = dword_1498C[2];
  v11[3] = dword_1498C[3];
  v9[0] = 71;
  v9[1] = dword_1499C[1];
  v9[2] = dword_1499C[2];
  v9[3] = dword_1499C[3];
  v10[0] = 16;
  v10[1] = dword_149AC[1];
  v10[2] = dword_149AC[2];
  v10[3] = dword_149AC[3];
  qmemcpy(v8, dword_149BC, sizeof(v8));
  v14 = sub_39820(a1: (int)aMiscVfs);
  if ( v14 == nullptr )
  {
    printf(a1: "file not found: 'Misc.vfs'\n");
    exit(status: 1);
  }
  sub_18920(a1: (int)v14);
  sub_293D0(a1: v14, a2: aWinfailCel, a3: &v13);
  free(a1: v14);
  v17 = malloc(a1: 27797);
  memset(a1: v17, a2: 0, a3: 27797);
  sub_2D930(a1: v13, a2: 0, a3: v17, a4: 209, a5: 0, a6: 0, a7: 0, a8: 0);
  free(a1: v13);
  sub_17520(a1: v17 + 921, a2: 209, a3: dword_69CF4 + 1, a4: 2, a5: 0);
  sub_17520(a1: v17 + 967, a2: 209, a3: dword_69CE8, a4: 3, a5: 0);
  sub_17520(a1: v17 + 25376, a2: 209, a3: dword_643B8, a4: 8, a5: 0);
  v0 = sub_18340(a1: 0);
  sub_17520(a1: v17 + 21783, a2: 209, a3: v0, a4: 2, a5: 0);
  v1 = sub_18340(a1: 2);
  sub_17520(a1: v17 + 21855, a2: 209, a3: v1, a4: 2, a5: 0);
  v2 = sub_18340(a1: 1);
  sub_17520(a1: v17 + 21910, a2: 209, a3: v2, a4: 2, a5: 0);
  sub_1FF30(a1: dword_60124, a2: 2, a3: v17 + 4633, a4: 209, a5: 208, a6: 0, a7: 109);
  v3 = sub_1FF30(a1: dword_60124, a2: 3, a3: v17 + 12366, a4: 209, a5: 208, a6: 0, a7: 109);
  for ( i = 0; i < 19; ++i )
  {
    v18 = malloc(a1: 86400);
    sub_2BCF0(a1: v18);
    for ( j = 0; j < 4; ++j )
    {
      v21 = v7[19 * j + i];
      v22 = v10[j];
      v16 = 0;
      if ( v21 < 0 )
      {
        v16 = -v21;
        v22 = v21 + v10[j];
        v21 = 0;
      }
      if ( v22 > 0 )
        sub_2F080(
          a1: 209 * (v16 + v11[j]) + v12[j] + v17,
          a2: 209,
          a3: v12[j] + v18 + 76 + 360 * (v21 + 20),
          a4: 360,
          a5: v9[j],
          a6: v22);
    }
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v18 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v19 == dword_69D64 )
      ;
    v19 = dword_69D64;
    free(a1: v18);
    v3 = i;
  }
  for ( k = sub_56523(a1: v3); ; k = free(a1: v18) )
  {
    v5 = (unsigned __int8)sub_5652E(a1: k);
    if ( v5 <= 0x7F )
      break;
    v18 = malloc(a1: 86400);
    sub_2BCF0(a1: v18);
    sub_2F080(a1: v17 + 55, a2: 209, a3: v18 + 21371, a4: 360, a5: 99, a6: 16);
    sub_2F080(a1: v17 + 3553, a2: 209, a3: v18 + 27436, a4: 360, a5: 209, a6: 82);
    sub_2F080(a1: v17 + 20900, a2: 209, a3: v18 + 57316, a4: 360, a5: 209, a6: 16);
    sub_2F080(a1: v17 + 24522, a2: 209, a3: v18 + 63505, a4: 360, a5: 71, a6: 16);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v18 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v19 == dword_69D64 )
      ;
    v19 = dword_69D64;
  }
  for ( i = 0; i < 13; ++i )
  {
    v18 = malloc(a1: 86400);
    sub_2BCF0(a1: v18);
    for ( j = 0; j < 4; ++j )
    {
      v21 = v8[13 * j + i];
      v22 = v10[j];
      if ( v22 + v21 > 200 )
        v22 = 200 - v21;
      if ( v22 > 0 )
        sub_2F080(
          a1: v12[j] + v17 + 209 * v11[j],
          a2: 209,
          a3: v12[j] + v18 + 76 + 360 * (v21 + 20),
          a4: 360,
          a5: v9[j],
          a6: v22);
    }
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v18 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v19 == dword_69D64 )
      ;
    v19 = dword_69D64;
    free(a1: v18);
    v5 = i;
  }
  sub_56523(a1: v5);
  return free(a1: v17);
}
