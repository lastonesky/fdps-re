// sub_46760  @0x46760-0x46D6B
// Hex-Rays decompilation, verbatim.
int *__cdecl sub_46760(int a1, const void *a2)
{
  int *result; // eax
  int *v3; // ebp
  int v4; // edx
  int v5; // eax
  int v6; // edx
  int v7; // eax
  const void *v8; // eax
  int v9; // eax
  const void *v10; // edx
  int v11; // eax
  int v12; // eax
  int v13; // esi
  int v14; // edi
  int v15; // ecx
  int v16; // eax
  int v17; // edi
  int v18; // edx
  int v19; // eax
  int v20; // eax
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // ecx
  int v25; // eax
  int v26; // eax
  int v27; // eax
  int v28; // eax
  _BYTE v29[24]; // [esp+0h] [ebp-50h]
  _WORD v30[6]; // [esp+18h] [ebp-38h] BYREF
  int v31; // [esp+24h] [ebp-2Ch] BYREF
  unsigned int v32; // [esp+28h] [ebp-28h] BYREF
  int v33; // [esp+2Ch] [ebp-24h] BYREF
  int v34; // [esp+30h] [ebp-20h]
  const void *v35; // [esp+34h] [ebp-1Ch]
  const void *v36; // [esp+38h] [ebp-18h]
  int v37; // [esp+3Ch] [ebp-14h]
  int v38; // [esp+40h] [ebp-10h]

  sub_45B80();
  result = (int *)sub_3C76B(a1: 136);
  v3 = result;
  if ( result != nullptr )
  {
    *result = a1;
    if ( *(_DWORD *)(a1 + 16) != 0 )
    {
      strcpy(&byte_69EF0, ".DIG driver required\n");
      sub_3C792(a1: (int)result, a2: 136);
      return nullptr;
    }
    else
    {
      sub_3DA33(a1, a2: a1, a3: 769, a4: 0, a5: (int)v30);
      v3[1] = v30[0] + 16 * v30[3];
      v4 = v30[1] + 16 * v30[2];
      v3[2] = v4;
      v5 = v4 + 8;
      v6 = (int)v3;
      v3[14] = -1;
      v3[21] = 0;
      v3[22] = 0;
      v3[25] = 0;
      v3[13] = v5;
      v7 = memset(a1: 0, a2: (int)&unk_6A038, a3: -1, a4: 24);
      v37 = 0;
      if ( a2 != nullptr )
      {
        qmemcpy(unk_6A038, a2, sizeof(unk_6A038));
        sub_465B0(a1: v3, a2);
        if ( v7 != 0 )
        {
          v6 = 1;
          v37 = 1;
          qmemcpy(v29, a2, sizeof(v29));
        }
      }
      if ( v37 == 0 )
      {
        sub_3E590(a1: v7, a2: v6, a3: 0, a4: *v3, a5: *v3);
        v36 = v8;
        if ( v8 != nullptr )
        {
          qmemcpy(unk_6A038, v8, sizeof(unk_6A038));
          sub_465B0(a1: v3, a2: v8);
          if ( v9 != 0 )
          {
            v37 = 1;
            qmemcpy(v29, v36, sizeof(v29));
          }
        }
      }
      if ( v37 == 0 && dword_6A030 == 1 )
      {
        v38 = v37;
        v34 = v37;
        while ( 1 )
        {
          v12 = *(_DWORD *)(*v3 + 12);
          if ( *(unsigned __int16 *)(v12 + 16) <= v38 )
            break;
          v10 = (const void *)(16 * HIWORD(*(_DWORD *)(v12 + 12)) + (unsigned __int16)*(_DWORD *)(v12 + 12) + v34);
          v35 = v10;
          if ( v38 == 0 )
            qmemcpy(unk_6A038, v10, sizeof(unk_6A038));
          sub_465B0(a1: v3, a2: v35);
          if ( v11 != 0 )
          {
            v37 = 1;
            qmemcpy(v29, v35, sizeof(v29));
            break;
          }
          v34 += 24;
          ++v38;
        }
      }
      if ( v37 != 0 )
      {
        qmemcpy(unk_6A038, v29, sizeof(unk_6A038));
        if ( dword_6A034 != 0 )
          v13 = 0x2000;
        else
          v13 = dword_69FF8;
        v3[10] = 0;
        v14 = (v13 + 15 - (__CFSHL__((v13 + 15) >> 31, 4) + 16 * ((v13 + 15) >> 31))) >> 4;
        do
        {
          if ( sub_3C7B9(a1: v14, a2: &v33, a3: &v32, a4: &v31) == 0 )
          {
            strcpy(&byte_69EF0, "Could not allocate DMA buffers\n");
            sub_3C792(a1: (int)v3, a2: 136);
            return nullptr;
          }
          v15 = v3[10];
          if ( v15 != 0 )
            sub_3C842(a1: v15, a2: v3[8], a3: v3[9]);
          v3[10] = v33;
          v3[8] = v32;
          v3[9] = v31;
        }
        while ( ((v32 >> 12) & 0xF0000) != ((v13 + (v32 >> 12) - 1) & 0xF0000) );
        v16 = sub_46130(a1: v14, a2: (int)v3);
        if ( v16 != 0 )
        {
          sub_3DA33(a1: v16, a2: *v3, a3: 773, a4: 0, a5: 0);
          *(_DWORD *)(*v3 + 20) = 1;
          v17 = v3[16];
          v18 = v3[4];
          v3[18] = v18 / (v17 * v3[15]);
          v3[17] = v18 / v17;
          v3[19] = 4 * (v18 / v17);
          v19 = sub_3C76B(a1: 4 * (v18 / v17));
          v3[20] = v19;
          if ( v19 != 0 )
          {
            v21 = dword_6A000;
            v3[24] = dword_6A000;
            v22 = sub_3C76B(a1: 2196 * v21);
            v3[23] = v22;
            if ( v22 != 0 )
            {
              v24 = 0;
              if ( v3[24] > 0 )
              {
                v22 = 0;
                do
                {
                  *(_DWORD *)(v3[23] + v22 + 4) = 1;
                  *(_DWORD *)(v3[23] + v22) = v3;
                  ++v24;
                  v22 += 2196;
                }
                while ( v24 < v3[24] );
              }
              sub_3DF06(a1: v22, a2: (int)sub_45F40);
              v3[3] = v25;
              if ( v25 == -1 )
              {
                v26 = a1;
                strcpy(&byte_69EF0, "Out of timer handles\n");
                if ( *(_DWORD *)(a1 + 24) != -1 )
                  v26 = sub_3D9AC(a1, a2: *(_DWORD *)(a1 + 24));
                sub_3DA33(a1: v26, a2: *v3, a3: 774, a4: 0, a5: 0);
                *(_DWORD *)(*v3 + 20) = 0;
                sub_3C842(a1: v3[10], a2: v3[8], a3: v3[9]);
                sub_3C792(a1: v3[23], a2: 2196 * v3[24]);
                sub_3C792(a1: v3[20], a2: v3[19]);
                sub_3C792(a1: (int)v3, a2: 136);
                return nullptr;
              }
              else
              {
                sub_3DFF1(a1: v25, a2: v25, a3: (int)v3);
                sub_3E15A(a1: v27, a2: v3[3], a3: dword_69FF0[0]);
                sub_3E323(a1: v28, a2: v3[3]);
                *(_DWORD *)(*v3 + 32) = sub_466B0;
                *(_DWORD *)(*v3 + 36) = v3;
                sub_54567(a1: v3);
                sub_544D5(a1: v3, a2: 0);
                sub_544D5(a1: v3, a2: 1);
                return v3;
              }
            }
            else
            {
              v23 = a1;
              strcpy(&byte_69EF0, "Could not allocate SAMPLE structures\n");
              if ( *(_DWORD *)(a1 + 24) != -1 )
                v23 = sub_3D9AC(a1, a2: *(_DWORD *)(a1 + 24));
              sub_3DA33(a1: v23, a2: *v3, a3: 774, a4: 0, a5: 0);
              *(_DWORD *)(*v3 + 20) = 0;
              sub_3C842(a1: v3[10], a2: v3[8], a3: v3[9]);
              sub_3C792(a1: v3[20], a2: v3[19]);
              sub_3C792(a1: (int)v3, a2: 136);
              return nullptr;
            }
          }
          else
          {
            v20 = a1;
            strcpy(&byte_69EF0, "Could not allocate build buffer\n");
            if ( *(_DWORD *)(a1 + 24) != -1 )
              v20 = sub_3D9AC(a1, a2: *(_DWORD *)(a1 + 24));
            sub_3DA33(a1: v20, a2: *v3, a3: 774, a4: 0, a5: 0);
            *(_DWORD *)(*v3 + 20) = 0;
            sub_3C842(a1: v3[10], a2: v3[8], a3: v3[9]);
            sub_3C792(a1: (int)v3, a2: 136);
            return nullptr;
          }
        }
        else
        {
          sub_3C842(a1: v3[10], a2: v3[8], a3: v3[9]);
          sub_3C792(a1: (int)v3, a2: 136);
          return nullptr;
        }
      }
      else
      {
        strcpy(&byte_69EF0, "Digital sound hardware not found\n");
        sub_3C792(a1: (int)v3, a2: 136);
        return nullptr;
      }
    }
  }
  else
  {
    strcpy(&byte_69EF0, "Could not allocate memory for driver\n");
  }
  return result;
}
