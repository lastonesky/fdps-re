// sub_2DEF0  @0x2DEF0-0x2E366
// Hex-Rays decompilation, verbatim.
int sub_2DEF0()
{
  int v0; // edx
  int v1; // eax
  int v2; // eax
  int v3; // eax
  _DWORD v5[3]; // [esp+Ch] [ebp-6Ch]
  unsigned __int8 *v6; // [esp+18h] [ebp-60h]
  int v7; // [esp+1Ch] [ebp-5Ch]
  int v8; // [esp+20h] [ebp-58h]
  int v9; // [esp+24h] [ebp-54h]
  int i; // [esp+28h] [ebp-50h]
  int v11; // [esp+2Ch] [ebp-4Ch]
  int v12; // [esp+30h] [ebp-48h]
  int v13; // [esp+34h] [ebp-44h]
  int v14; // [esp+38h] [ebp-40h]
  int v15; // [esp+3Ch] [ebp-3Ch]
  int v16; // [esp+40h] [ebp-38h]
  int k; // [esp+44h] [ebp-34h]
  int v18; // [esp+48h] [ebp-30h]
  int v19; // [esp+4Ch] [ebp-2Ch]
  int v20; // [esp+50h] [ebp-28h]
  unsigned int v21; // [esp+54h] [ebp-24h]
  int v22; // [esp+58h] [ebp-20h]
  int j; // [esp+5Ch] [ebp-1Ch]
  int v24; // [esp+60h] [ebp-18h]
  int v25; // [esp+64h] [ebp-14h]
  int v26; // [esp+68h] [ebp-10h]
  int v27; // [esp+6Ch] [ebp-Ch]
  int v28; // [esp+70h] [ebp-8h]
  int v29; // [esp+74h] [ebp-4h]

  v16 = 4;
  v18 = 640;
  v21 = 7;
  v22 = -1;
  v5[0] = *(_DWORD *)"(";
  v5[1] = 180;
  v5[2] = dword_2B028[1];
  v28 = 13;
  v29 = 8;
  v24 = *(__int16 *)(dword_69CB0[0] + 7);
  v25 = *(__int16 *)(dword_69CB0[0] + 9);
  v26 = dword_69CE4 / 24;
  v0 = dword_69CE0 % 24;
  v27 = dword_69CE0 / 24;
  v11 = malloc(a1: 64000);
  v7 = sub_2E3D0(a1: v11, a2: v0);
  if ( v25 > 40 )
  {
    v16 = 3;
    v18 = 896;
  }
  v12 = 1536 * v28 + 3072 * v26;
  v13 = 1536 * v29 + 3072 * v27;
  v14 = 1536 * v24;
  v15 = 1536 * v25;
  v8 = malloc(a1: 0x4000);
  for ( i = 0; ; ++i )
  {
    v1 = i;
    if ( i >= v25 )
      break;
    for ( j = 0; j < v24; ++j )
    {
      sub_2B790(a1: j, a2: i);
      v9 = word_69D04;
      *(_DWORD *)(v8 + 4 * (j + (i << 6))) = 576 * word_69D04 + v7 + 6;
    }
  }
  for ( j = 1; j < 8; ++j )
  {
    sub_2E4A0(
      a1: v11,
      a2: v12
    + (((v14 - v12) * (j + 1) - (__CFSHL__(((v14 - v12) * (j + 1)) >> 31, 3) + 8 * (((v14 - v12) * (j + 1)) >> 31))) >> 3),
      a3: v13
    + (((j + 1) * (v15 - v13) - (__CFSHL__(((j + 1) * (v15 - v13)) >> 31, 3) + 8 * (((j + 1) * (v15 - v13)) >> 31))) >> 3),
      a4: j * v18 / 7 + 128,
      a5: v8);
    memmove(a1: 655360, a2: v11, a3: 64000);
    v1 = j;
  }
  v2 = sub_56523(a1: v1);
  while ( (unsigned __int8)sub_5652E(a1: v2) > 0x7Fu )
  {
    v20 = dword_69D64;
    if ( dword_69D64 - v19 < 2 )
    {
      v2 = v20 - v19;
      if ( v20 - v19 >= 0 )
        continue;
    }
    for ( k = 0; k < dword_60150; ++k )
    {
      v6 = (unsigned __int8 *)(80 * k + dword_69CD8);
      if ( (v6[5] & 1) == 0 )
        sub_2E370(
          a1: *v6 * v16 + 160 - v16 * v24 / 2,
          a2: v16 * v6[1] + 100 - v16 * v25 / 2,
          a3: v21 + v5[v6[6]],
          a4: v16);
    }
    sub_2E370(
      a1: dword_69CD4 / 24 * v16 + 160 - v16 * v24 / 2,
      a2: dword_69CCC / 24 * v16 + 100 - v16 * v25 / 2,
      a3: v21 + 130,
      a4: v16);
    v21 += v22;
    if ( v21 >= 8 )
    {
      v22 = -v22;
      v21 += v22;
    }
    v2 = dword_69D64;
    v19 = dword_69D64;
  }
  for ( j = 6; j > 0; --j )
  {
    v3 = (v14 - v12) * (j + 1);
    sub_2E4A0(
      a1: v11,
      a2: v12 + ((v3 - (__CFSHL__(v3 >> 31, 3) + 8 * (v3 >> 31))) >> 3),
      a3: v13
    + (((j + 1) * (v15 - v13) - (__CFSHL__(((j + 1) * (v15 - v13)) >> 31, 3) + 8 * (((j + 1) * (v15 - v13)) >> 31))) >> 3),
      a4: j * v18 / 7 + 128,
      a5: v8);
    memmove(a1: 655360, a2: v11, a3: 64000);
  }
  free(a1: v11);
  free(a1: v8);
  return free(a1: v7);
}
