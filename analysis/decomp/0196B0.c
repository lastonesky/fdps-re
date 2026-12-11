// sub_196B0  @0x196B0-0x19F5E
// Hex-Rays decompilation, verbatim.
int __cdecl sub_196B0(int a1, int a2, int a3, int *a4, int *a5, int a6, int a7)
{
  int v7; // eax
  int v8; // eax
  int v9; // et2
  int v11[3]; // [esp+0h] [ebp-D4h] BYREF
  int v12; // [esp+Ch] [ebp-C8h]
  int v13; // [esp+10h] [ebp-C4h]
  int v14; // [esp+14h] [ebp-C0h]
  int v15; // [esp+18h] [ebp-BCh]
  char *v16; // [esp+1Ch] [ebp-B8h]
  int v17; // [esp+20h] [ebp-B4h]
  _DWORD v18[6]; // [esp+24h] [ebp-B0h] BYREF
  _DWORD v19[6]; // [esp+3Ch] [ebp-98h]
  _DWORD v20[6]; // [esp+54h] [ebp-80h]
  int v21; // [esp+6Ch] [ebp-68h] BYREF
  int v22; // [esp+70h] [ebp-64h]
  int v23; // [esp+74h] [ebp-60h]
  int v24; // [esp+78h] [ebp-5Ch]
  int v25; // [esp+7Ch] [ebp-58h]
  int v26; // [esp+80h] [ebp-54h]
  int v27; // [esp+84h] [ebp-50h]
  int v28; // [esp+88h] [ebp-4Ch]
  int v29; // [esp+8Ch] [ebp-48h]
  int v30; // [esp+90h] [ebp-44h]
  int v31; // [esp+94h] [ebp-40h]
  int v32; // [esp+98h] [ebp-3Ch]
  int v33; // [esp+9Ch] [ebp-38h]
  int i; // [esp+A0h] [ebp-34h]
  int v35; // [esp+A4h] [ebp-30h]
  int v36; // [esp+A8h] [ebp-2Ch]
  int v37; // [esp+ACh] [ebp-28h]
  int v38; // [esp+B0h] [ebp-24h]
  int v39; // [esp+B4h] [ebp-20h]
  int v40; // [esp+B8h] [ebp-1Ch]
  int v41; // [esp+BCh] [ebp-18h]
  int v42; // [esp+C0h] [ebp-14h]
  int v43; // [esp+C4h] [ebp-10h]
  int v44; // [esp+C8h] [ebp-Ch]
  int v45; // [esp+CCh] [ebp-8h]
  int v46; // [esp+D0h] [ebp-4h]

  qmemcpy(v20, &dword_18C50, sizeof(v20));
  qmemcpy(v19, &dword_18C68, sizeof(v19));
  v27 = 1;
  v28 = 0;
  v30 = 0;
  v11[0] = malloc(a1: &loc_16480);
  v11[1] = 368;
  v11[2] = 248;
  v16 = nullptr;
  v17 = 0;
  v36 = sub_144D0(a1: a3);
  for ( i = 0; i < v36; ++i )
  {
    v43 = sub_140E0(a1: a3, a2: i);
    if ( *(_BYTE *)(v43 + 5) != 0 )
      ++v28;
  }
  if ( v28 == 0 )
    v28 = 1;
  v24 = sub_2CFA0(a1);
  v25 = sub_2CFA0(a1: a2);
  v41 = sub_25110(a1, a2: 0);
  v41 = sub_251D0(a1, a2: v41);
  v45 = sub_18B30(a1: v41);
  v42 = *(unsigned __int8 *)(v45 + 9);
  v7 = rand(a1: v42);
  v9 = v7 % 100;
  v8 = v7 / 100;
  if ( v9 < 3 )
    v27 = 2;
  if ( v42 == 2 )
    v27 = 2;
  if ( rand(a1: v8) % 100 < 3 )
    v27 = 2;
  while ( --v27 != -1 )
  {
    v29 = 0;
    v32 = *(unsigned __int16 *)(v25 + 64);
    sub_19F60(a1, a2, a3: v18);
    v23 = a3;
    sub_14540(a1: &v21, a2: 1);
    v43 = sub_140E0(a1: a3, a2: 0);
    v40 = *(unsigned __int8 *)(v43 + 4);
    if ( v40 != 0 )
    {
      v12 = 24;
      v13 = 24;
      while ( v21 < v40 )
      {
        memset(a1: v11[0], a2: 0, a3: &loc_16480);
        v14 = a6;
        v15 = 0;
        sub_14140(a1: v11, a2: 0);
        v14 = a3;
        v15 = v21;
        sub_14140(a1: v11, a2: 1);
        sub_192F0(a1: v11[0], a2: 368, a3: a1);
        while ( (inp(a1: 986) & 8) == 0 )
          ;
        while ( (inp(a1: 986) & 8) != 0 )
          ;
        sub_2F080(a1: v11[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
        while ( v38 == dword_69D64 )
          ;
        v38 = dword_69D64;
        sub_14540(a1: &v21, a2: 0);
      }
      if ( *(_BYTE *)(v24 + 6) != 0 )
        v35 = 1;
      else
        v35 = -1;
      sub_1A350(a1: a6, a2: a7, a3: a5, a4: v11, a5: v35);
      v44 = a6;
      a6 = a7;
      a7 = v44;
    }
    do
    {
      if ( v22 == 0 )
      {
        v43 = sub_140E0(a1: a3, a2: v21);
        v31 = -1;
        v39 = 1;
        if ( *(_BYTE *)(v43 + 5) != 0 )
        {
          ++v29;
          v26 = v32 - v18[5] * v29 / v28;
          if ( v26 < 0 )
            v26 = 0;
          *(_WORD *)(v25 + 64) = v26;
          if ( v18[0] != 0 )
          {
            v39 = 0;
            sub_2A1C0(a1: &aNnnmissWav[3]);
          }
          else
          {
            v30 = 5;
            v31 = 1;
          }
        }
      }
      if ( v40 != 0 )
        v33 = 0;
      else
        v33 = v19[v30];
      memset(a1: v11[0], a2: 0, a3: &loc_16480);
      v12 = 24;
      v13 = 24;
      v14 = a6;
      v15 = 0;
      sub_14140(a1: v11, a2: 0);
      if ( *(_BYTE *)(v24 + 6) != 0 )
        v37 = -1;
      else
        v37 = 1;
      sub_14540(a1: a5, a2: 0);
      if ( v31 < 0 )
      {
        v16 = nullptr;
        v17 = 0;
      }
      else
      {
        v16 = (char *)&loc_27FFE + 2;
        v17 = 3;
      }
      v12 = v20[v30] * v37 + 24;
      v13 = v33 * v37 + 24;
      v14 = a5[2];
      v15 = *a5;
      sub_14140(a1: v11, a2: 0);
      v16 = nullptr;
      v17 = 0;
      v12 = 24;
      v13 = 24;
      v14 = a3;
      v15 = v21;
      sub_14140(a1: v11, a2: v39);
      if ( v40 == 0 )
        sub_192F0(a1: v11[0], a2: 368, a3: a1);
      sub_192F0(a1: v11[0], a2: 368, a3: a2);
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v11[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
      while ( v38 == dword_69D64 )
        ;
      v38 = dword_69D64;
      if ( v18[1] != 0 && *(_BYTE *)(v43 + 5) != 0 && v22 == 0 )
      {
        outp(a1: 968, a2: 0);
        outp(a1: 969, a2: 63);
        outp(a1: 969, a2: 63);
        outp(a1: 969, a2: 63);
        j___delay(a1: 50);
        outp(a1: 968, a2: 0);
        outp(a1: 969, a2: 0);
        outp(a1: 969, a2: 0);
        outp(a1: 969, a2: 0);
      }
      if ( v30 != 0 )
        --v30;
    }
    while ( sub_14540(a1: &v21, a2: 0) == 0 );
    if ( v26 == 0 )
      v27 = 0;
    if ( v27 != 0 && v40 != 0 )
    {
      sub_1A350(a1: a6, a2: a7, a3: a4, a4: v11, a5: -v35);
      v44 = a6;
      a6 = a7;
      a7 = v44;
    }
  }
  v16 = nullptr;
  v17 = 0;
  v12 = 24;
  v13 = 24;
  for ( i = 0; i < 12; ++i )
  {
    memset(a1: v11[0], a2: 0, a3: &loc_16480);
    v14 = a6;
    v15 = 0;
    sub_14140(a1: v11, a2: 0);
    sub_14540(a1: a5, a2: 0);
    v14 = a5[2];
    v15 = *a5;
    sub_14140(a1: v11, a2: 0);
    sub_192F0(a1: v11[0], a2: 368, a3: a2);
    if ( v40 == 0 )
    {
      sub_14540(a1: a4, a2: 0);
      v14 = a4[2];
      v15 = *a4;
      sub_14140(a1: v11, a2: 0);
      sub_192F0(a1: v11[0], a2: 368, a3: a1);
    }
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v11[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v38 == dword_69D64 )
      ;
    v38 = dword_69D64;
  }
  free(a1: v11[0]);
  v46 = v26;
  return v26;
}
