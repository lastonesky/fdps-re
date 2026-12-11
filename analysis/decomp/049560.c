// sub_49560  @0x49560-0x49C02
// Hex-Rays decompilation, verbatim.
int *__cdecl sub_49560(int a1, const void *a2)
{
  int *result; // eax
  int *v3; // ebp
  const char *v4; // eax
  _BYTE *v5; // eax
  int v6; // edx
  char *v7; // esi
  char *v8; // edi
  char v9; // al
  char v10; // al
  char *v11; // esi
  char *v12; // edi
  char v13; // al
  char v14; // al
  int v15; // eax
  const void *v16; // edx
  int v17; // eax
  int v18; // eax
  int v19; // eax
  int v20; // eax
  int v21; // esi
  int v22; // eax
  int v23; // eax
  int *v24; // esi
  int v25; // eax
  int v26; // eax
  int v27; // edi
  int v28; // eax
  int v29; // eax
  _BYTE v30[24]; // [esp+0h] [ebp-50h]
  _BYTE v31[4]; // [esp+18h] [ebp-38h] BYREF
  __int16 v32; // [esp+1Ch] [ebp-34h]
  _WORD v33[6]; // [esp+24h] [ebp-2Ch] BYREF
  int v34; // [esp+30h] [ebp-20h]
  const void *v35; // [esp+34h] [ebp-1Ch]
  int v36; // [esp+38h] [ebp-18h]
  const void *v37; // [esp+3Ch] [ebp-14h]
  int v38; // [esp+40h] [ebp-10h]

  sub_47BA0();
  result = (int *)sub_3C76B(a1: 464);
  v3 = result;
  if ( result != nullptr )
  {
    *result = a1;
    if ( *(_DWORD *)(a1 + 16) == 1 )
    {
      sub_3DA33(a1, a2: a1, a3: 769, a4: 0, a5: (int)v33);
      v3[1] = v33[0] + 16 * v33[3];
      v3[2] = v33[1] + 16 * v33[2];
      v4 = (const char *)(16 * HIWORD(*(_DWORD *)v3[1]) + (unsigned __int16)*(_DWORD *)v3[1]);
      if ( v4 != nullptr && *v4 != 0 )
      {
        v5 = (_BYTE *)getenv(a1: v4);
        if ( v5 != nullptr && *v5 != 0 )
          strncpy(a1: v3[2], a2: v5, a3: 128);
      }
      v6 = 16 * HIWORD(*(_DWORD *)(v3[1] + 4)) + (unsigned __int16)*(_DWORD *)(v3[1] + 4);
      if ( v6 != 0 && *(_BYTE *)v6 != 0 )
      {
        v7 = aSample;
        v8 = (char *)(v3[2] + 128);
        do
        {
          v9 = *v7;
          *v8 = *v7;
          if ( v9 == 0 )
            break;
          v10 = v7[1];
          v7 += 2;
          v8[1] = v10;
          v8 += 2;
        }
        while ( v10 != 0 );
        v11 = (char *)v6;
        v12 = (char *)(v3[2] + 128 + strlen((const char *)(v3[2] + 128)));
        do
        {
          v13 = *v11;
          *v12 = *v11;
          if ( v13 == 0 )
            break;
          v14 = v11[1];
          v11 += 2;
          v12[1] = v14;
          v12 += 2;
        }
        while ( v14 != 0 );
      }
      else
      {
        *(_BYTE *)(v3[2] + 128) = 0;
      }
      v15 = memset(a1: 1, a2: (int)&unk_6A038, a3: -1, a4: 24);
      v36 = 0;
      if ( a2 != nullptr )
      {
        qmemcpy(unk_6A038, a2, sizeof(unk_6A038));
        sub_49430(a1: v3, a2);
        if ( v15 != 0 )
        {
          v6 = 1;
          v36 = 1;
          qmemcpy(v30, a2, sizeof(v30));
        }
      }
      if ( v36 == 0 )
      {
        sub_3E590(a1: v15, a2: v6, a3: 1, a4: *v3, a5: *v3);
        v35 = (const void *)v15;
        if ( v15 != 0 )
        {
          qmemcpy(unk_6A038, (const void *)v15, sizeof(unk_6A038));
          sub_49430(a1: v3, a2: (const void *)v15);
          if ( v15 != 0 )
          {
            v15 = 1;
            v36 = 1;
            qmemcpy(v30, v35, sizeof(v30));
          }
        }
      }
      if ( v36 == 0 && dword_6A030 == 1 )
      {
        v38 = v36;
        v34 = v36;
        while ( 1 )
        {
          v15 = *(_DWORD *)(*v3 + 12);
          if ( *(unsigned __int16 *)(v15 + 16) <= v38 )
            break;
          v16 = (const void *)(16 * HIWORD(*(_DWORD *)(v15 + 12)) + (unsigned __int16)*(_DWORD *)(v15 + 12) + v34);
          v37 = v16;
          if ( v38 == 0 )
            qmemcpy(unk_6A038, v16, sizeof(unk_6A038));
          sub_49430(a1: v3, a2: v37);
          if ( v17 != 0 )
          {
            v15 = 1;
            v36 = 1;
            qmemcpy(v30, v37, sizeof(v30));
            break;
          }
          v34 += 24;
          ++v38;
        }
      }
      if ( v36 != 0 )
      {
        qmemcpy(unk_6A038, v30, sizeof(unk_6A038));
        sub_3DA33(a1: v15, a2: *v3, a3: 773, a4: 0, a5: 0);
        *(_DWORD *)(*v3 + 20) = 1;
        sub_3DA33(a1: (int)v33, a2: *v3, a3: 1281, a4: 0, a5: (int)v33);
        if ( v33[0] != 0 )
        {
          v19 = dword_6A01C;
          v3[7] = dword_6A01C;
          v20 = off_60380(a1: 1748 * v19);
          v3[6] = v20;
          if ( v20 != 0 )
          {
            v21 = 0;
            if ( v3[7] > 0 )
            {
              v22 = 0;
              do
              {
                *(_DWORD *)(v3[6] + v22 + 4) = 1;
                *(_DWORD *)(v3[6] + v22) = v3;
                ++v21;
                v22 += 1748;
              }
              while ( v21 < v3[7] );
            }
            v23 = 1000000 / dword_6A018;
            v3[104] = 0;
            v3[105] = 0;
            v3[106] = 0;
            v3[107] = 0;
            v3[5] = 0;
            v24 = v3;
            v3[4] = v23;
            v25 = (int)(v3 + 16);
            do
            {
              ++v24;
              v24[7] = 0;
              v24[23] = 0;
              v24[39] = 0;
              v24[55] = 0;
              v24[71] = 0;
              v24[87] = 0;
            }
            while ( v24 != (int *)v25 );
            sub_3DF06(a1: v25, a2: (int)sub_48D00);
            v3[3] = v26;
            if ( v26 == -1 )
            {
              strcpy(&byte_69EF0, "Out of timer handles\n");
              sub_3DA33(a1: *v3, a2: *v3, a3: 774, a4: 0, a5: 0);
              *(_DWORD *)(*v3 + 20) = 0;
              sub_3C792(a1: v3[6], a2: 1748 * v3[7]);
              sub_3C792(a1: (int)v3, a2: 464);
              return nullptr;
            }
            else
            {
              sub_3DFF1(a1: v26, a2: v26, a3: (int)v3);
              *(_DWORD *)(*v3 + 32) = sub_49500;
              v27 = 0;
              *(_DWORD *)(*v3 + 36) = v3;
              do
              {
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 114, a4: 0);
                sub_47D50(a1: (int)v3, a2: v27 | 0xC0, a3: 0, a4: 0);
                sub_47D50(a1: (int)v3, a2: v27 | 0xE0, a3: 0, a4: 64);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 112, a4: 0);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 1, a4: 0);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 7, a4: dword_6A020);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 10, a4: 64);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 11, a4: 127);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 64, a4: 0);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 91, a4: 40);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 93, a4: 0);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 100, a4: 0);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 101, a4: 0);
                sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 38, a4: 0);
                v28 = sub_47D50(a1: (int)v3, a2: v27 | 0xB0, a3: 6, a4: dword_6A02C);
                if ( v3[106] > 0 )
                {
                  v32 = *((_WORD *)v3 + 212);
                  sub_3DA33(a1: (int)v31, a2: *v3, a3: 1282, a4: (int)v31, a5: 0);
                  v3[106] = 0;
                  v3[107] = 0;
                }
                if ( (v27 & 3) == 0 )
                  sub_3DB3B(a1: v28, a2: 3);
                ++v27;
              }
              while ( v27 < 16 );
              sub_3E15A(a1: v28, a2: v3[3], a3: dword_6A018);
              sub_3E323(a1: v29, a2: v3[3]);
              return v3;
            }
          }
          else
          {
            strcpy(&byte_69EF0, "Could not allocate SEQUENCE structures\n");
            sub_3DA33(a1: 0, a2: *v3, a3: 774, a4: 0, a5: 0);
            *(_DWORD *)(*v3 + 20) = 0;
            sub_3C792(a1: (int)v3, a2: 464);
            return nullptr;
          }
        }
        else
        {
          strcpy(&byte_69EF0, "Could not initialize instrument manager\n");
          sub_3DA33(a1: v18, a2: *v3, a3: 774, a4: 0, a5: 0);
          *(_DWORD *)(*v3 + 20) = 0;
          sub_3C792(a1: (int)v3, a2: 464);
          return nullptr;
        }
      }
      else
      {
        strcpy(&byte_69EF0, "XMIDI sound hardware not found\n");
        sub_3C792(a1: (int)v3, a2: 464);
        return nullptr;
      }
    }
    else
    {
      strcpy(&byte_69EF0, ".MDI driver required\n");
      sub_3C792(a1: (int)result, a2: 464);
      return nullptr;
    }
  }
  else
  {
    strcpy(&byte_69EF0, "Could not allocate memory for driver\n");
  }
  return result;
}
