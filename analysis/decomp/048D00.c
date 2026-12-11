// sub_48D00  @0x48D00-0x49421
// Hex-Rays decompilation, verbatim.
void __cdecl sub_48D00(int *a1)
{
  int v1; // eax
  int v2; // eax
  int v3; // ecx
  int v4; // esi
  int v5; // edi
  int v6; // ebx
  _DWORD *v7; // eax
  int v8; // ecx
  int v9; // eax
  int v10; // edx
  int v11; // edx
  unsigned __int8 *v12; // ebx
  unsigned int v13; // eax
  unsigned __int8 *v14; // ebx
  int v15; // eax
  int v16; // edx
  _DWORD *v17; // eax
  int v18; // ebx
  int v19; // eax
  int v20; // esi
  int v21; // ebx
  int v22; // eax
  char v23; // dl
  int v24; // eax
  _DWORD *v25; // eax
  int v26; // esi
  int v27; // eax
  char *v28; // edi
  char *v29; // eax
  unsigned int v30; // edi
  unsigned int v31; // eax
  int v32; // eax
  int v33; // eax
  int v34; // eax
  int v35; // ebx
  int v36; // esi
  int v37; // eax
  unsigned __int8 *v38; // ebx
  _DWORD *v39; // eax
  int v40; // edx
  int v41; // ecx
  int v42; // edi
  int v43; // edx
  int v44; // ebx
  int v45; // eax
  int v46; // ebx
  int v47; // edx
  int v48; // esi
  int v49; // ecx
  int v50; // ebx
  int v51; // eax
  int v52; // ebx
  int v53; // edx
  int v54; // esi
  int v55; // ecx
  int v56; // ebx
  _DWORD *v57; // [esp-4h] [ebp-20h]
  _BYTE v58[4]; // [esp+0h] [ebp-1Ch] BYREF
  __int16 v59; // [esp+4h] [ebp-18h]
  char *v60; // [esp+Ch] [ebp-10h]

  if ( a1[5] == 0 && dword_61124 == 0 )
  {
    v1 = a1[7];
    dword_61124 = 1;
    dword_6A0E0 = v1;
    dword_6A0D8 = a1[6];
    while ( dword_6A0E0 != 0 )
    {
      v2 = dword_6A0D8;
      if ( *(_DWORD *)(dword_6A0D8 + 4) == 4 )
      {
        ++*(_DWORD *)(dword_6A0D8 + 48);
        v3 = *(_DWORD *)(v2 + 68) + *(_DWORD *)(v2 + 84);
        dword_6A0F0 = 0;
        *(_DWORD *)(v2 + 84) = v3;
        while ( 1 )
        {
          v4 = *(_DWORD *)(dword_6A0D8 + 84);
          if ( v4 < 100 )
            break;
          v5 = *(_DWORD *)(dword_6A0D8 + 1296);
          *(_DWORD *)(dword_6A0D8 + 84) = v4 - 100;
          if ( v5 > 0 )
          {
            dword_6A0DC = 0;
            do
            {
              v6 = dword_6A0D8;
              v7 = (_DWORD *)(dword_6A0D8 + 4 * dword_6A0DC);
              if ( v7[325] != -1 )
              {
                v8 = v7[389] - 1;
                v7[389] = v8;
                if ( v8 <= 0 )
                {
                  sub_48410(a1: v6, a2: v7[325] | 0x80, a3: v7[357], a4: 0, a5: 0);
                  v9 = dword_6A0D8;
                  *(_DWORD *)(dword_6A0D8 + 4 * dword_6A0DC + 1300) = -1;
                  v10 = *(_DWORD *)(v9 + 1296) - 1;
                  *(_DWORD *)(v9 + 1296) = v10;
                  if ( v10 == 0 )
                    break;
                }
              }
              ++dword_6A0DC;
            }
            while ( dword_6A0DC < 32 );
          }
          v11 = *(_DWORD *)(dword_6A0D8 + 44) - 1;
          *(_DWORD *)(dword_6A0D8 + 44) = v11;
          if ( v11 <= 0 )
          {
            while ( 1 )
            {
              while ( 1 )
              {
                v12 = *(unsigned __int8 **)(dword_6A0D8 + 20);
                v13 = *v12;
                dword_6A0EC = v13;
                if ( v13 < 0x80 || dword_6A0F0 != 0 )
                {
                  if ( dword_6A0F0 == 0 )
                  {
                    v37 = dword_6A0D8;
                    v38 = *(unsigned __int8 **)(dword_6A0D8 + 20);
                    *(_DWORD *)(dword_6A0D8 + 20) = v38 + 1;
                    *(_DWORD *)(v37 + 44) = *v38;
                  }
                  goto LABEL_67;
                }
                if ( v13 >= 0xF7 )
                  break;
                if ( v13 != 240 )
                  goto LABEL_41;
LABEL_38:
                dword_6A0D0 = *(_DWORD *)(dword_6A0D8 + 20) + 1;
                v27 = sub_47F40(a1: &dword_6A0D0);
                v28 = *(char **)(dword_6A0D8 + 20);
                dword_6A0F4 = dword_6A0D0 - (_DWORD)v28 + v27;
                v29 = v28;
                v30 = dword_6A0F4;
                v60 = v29;
                sub_47D00((int)a1);
                if ( v30 > 0x200 )
                  v30 = 512;
                memmove(a1: (char *)(a1[2] + 256), a2: v60, a3: v30);
                ++a1[106];
                sub_47D00((int)a1);
                *(_DWORD *)(dword_6A0D8 + 20) += dword_6A0F4;
              }
              if ( v13 <= 0xF7 )
                goto LABEL_38;
              if ( v13 == 255 )
              {
                v14 = v12 + 2;
                v57 = (_DWORD *)(dword_6A0D8 + 20);
                dword_6A0F8 = *(v14 - 1);
                *(_DWORD *)(dword_6A0D8 + 20) = v14;
                dword_6A0F4 = sub_47F40(a1: v57);
                if ( (unsigned int)dword_6A0F8 < 0x51 )
                {
                  if ( dword_6A0F8 != 47 )
                    goto LABEL_37;
                  dword_6A0F0 = 1;
                  v15 = dword_6A0D8;
                  v16 = *(_DWORD *)(dword_6A0D8 + 40);
                  if ( v16 != 0 && (*(_DWORD *)(dword_6A0D8 + 40) = v16 - 1, v16 == 1) )
                  {
                    sub_406A5(a1: v15, a2: v15);
                    v19 = dword_6A0D8;
                    v20 = *(_DWORD *)(dword_6A0D8 + 36);
                    *(_DWORD *)(dword_6A0D8 + 4) = 2;
                    if ( v20 == 0 )
                      goto LABEL_37;
                    (*(void (__cdecl **)(int))(v19 + 36))(a1: v19);
                    *(_DWORD *)(dword_6A0D8 + 20) += dword_6A0F4;
                  }
                  else
                  {
                    v17 = (_DWORD *)dword_6A0D8;
                    *(_DWORD *)(dword_6A0D8 + 88) = 0;
                    v17[23] = -1;
                    v18 = v17[4];
                    v17[26] = 0;
                    v17[5] = v18 + 8;
                    *(_DWORD *)(dword_6A0D8 + 20) += dword_6A0F4;
                  }
                }
                else if ( (unsigned int)dword_6A0F8 <= 0x51 )
                {
                  dword_6A0E8 = *(unsigned __int8 *)(*(_DWORD *)(dword_6A0D8 + 20) + 2)
                              + (*(unsigned __int8 *)(*(_DWORD *)(dword_6A0D8 + 20) + 1) << 8)
                              + (**(unsigned __int8 **)(dword_6A0D8 + 20) << 16);
                  *(_DWORD *)(dword_6A0D8 + 108) = 16 * dword_6A0E8;
                  *(_DWORD *)(dword_6A0D8 + 20) += dword_6A0F4;
                }
                else
                {
                  if ( dword_6A0F8 == 88 )
                  {
                    v21 = dword_6A0D8;
                    *(_DWORD *)(dword_6A0D8 + 96) = **(unsigned __int8 **)(dword_6A0D8 + 20);
                    dword_6A0E8 = *(unsigned __int8 *)(*(_DWORD *)(v21 + 20) + 1) - 2;
                    v22 = 16000000 / dword_6A018;
                    v23 = dword_6A0E8;
                    dword_6A0E4 = 16000000 / dword_6A018;
                    if ( dword_6A0E8 >= 0 )
                    {
                      v24 = v22 << dword_6A0E8;
                    }
                    else
                    {
                      dword_6A0E8 = -dword_6A0E8;
                      v24 = v22 >> -v23;
                    }
                    *(_DWORD *)(v21 + 100) = v24;
                    v25 = (_DWORD *)dword_6A0D8;
                    *(_DWORD *)(dword_6A0D8 + 104) = 0;
                    v25[22] = 0;
                    v26 = v25[26] - v25[25];
                    ++v25[23];
                    v25[26] = v26;
                  }
LABEL_37:
                  *(_DWORD *)(dword_6A0D8 + 20) += dword_6A0F4;
                }
              }
              else
              {
LABEL_41:
                dword_6A0D4 = dword_6A0EC & 0xF;
                dword_6A0EC &= 0xF0u;
                sub_48410(
                  a1: dword_6A0D8,
                  a2: **(_BYTE **)(dword_6A0D8 + 20),
                  a3: *(unsigned __int8 *)(*(_DWORD *)(dword_6A0D8 + 20) + 1),
                  a4: *(unsigned __int8 *)(*(_DWORD *)(dword_6A0D8 + 20) + 2),
                  a5: 1);
                if ( dword_6A0EC == 144 )
                {
                  v33 = 0;
                  dword_6A0DC = 0;
                  do
                  {
                    if ( *(_DWORD *)(dword_6A0D8 + v33 + 1300) == -1 )
                      break;
                    v33 += 4;
                    ++dword_6A0DC;
                  }
                  while ( v33 < 128 );
                  if ( dword_6A0DC == 32 )
                  {
                    strcpy(&byte_69EF0, "Internal note queue overflow\n");
                    sub_406A5(a1: v33, a2: dword_6A0D8);
                    dword_61124 = 0;
                    *(_DWORD *)(dword_6A0D8 + 4) = 2;
                    return;
                  }
                  v34 = dword_6A0D8;
                  v35 = dword_6A0DC;
                  v36 = dword_6A0D4;
                  ++*(_DWORD *)(dword_6A0D8 + 1296);
                  *(_DWORD *)(v34 + 4 * v35 + 1300) = v36;
                  *(_DWORD *)(v34 + 4 * v35 + 1428) = *(unsigned __int8 *)(*(_DWORD *)(v34 + 20) + 1);
                  *(_DWORD *)(v34 + 20) += 3;
                  *(_DWORD *)(dword_6A0D8 + 4 * dword_6A0DC + 1556) = sub_47F40(a1: (_DWORD *)(v34 + 20));
                }
                else
                {
                  v31 = **(_BYTE **)(dword_6A0D8 + 20) & 0xF0;
                  if ( v31 < 0xB0 )
                  {
                    if ( v31 < 0x90 )
                    {
                      if ( v31 == 128 )
                        goto LABEL_55;
                    }
                    else if ( v31 <= 0x90 || v31 == 160 )
                    {
LABEL_55:
                      v32 = 3;
                      goto LABEL_58;
                    }
                  }
                  else
                  {
                    if ( v31 <= 0xB0 )
                      goto LABEL_55;
                    if ( v31 < 0xD0 )
                    {
                      if ( v31 == 192 )
                      {
LABEL_56:
                        v32 = 2;
                        goto LABEL_58;
                      }
                    }
                    else
                    {
                      if ( v31 <= 0xD0 )
                        goto LABEL_56;
                      if ( v31 == 224 )
                        goto LABEL_55;
                    }
                  }
                  v32 = 0;
LABEL_58:
                  *(_DWORD *)(dword_6A0D8 + 20) += v32;
                }
              }
            }
          }
LABEL_67:
          if ( dword_6A0F0 == 0 )
          {
            v39 = (_DWORD *)dword_6A0D8;
            v40 = *(_DWORD *)(dword_6A0D8 + 100) + *(_DWORD *)(dword_6A0D8 + 104);
            v41 = *(_DWORD *)(dword_6A0D8 + 108);
            *(_DWORD *)(dword_6A0D8 + 104) = v40;
            if ( v40 >= v41 )
            {
              v42 = v39[22];
              v39[26] = v40 - v41;
              ++v42;
              v43 = v39[24];
              v39[22] = v42;
              if ( v42 >= v43 )
              {
                v44 = v39[23];
                v39[22] = 0;
                v39[23] = v44 + 1;
              }
            }
          }
        }
        if ( dword_6A0F0 == 0 )
        {
          if ( *(_DWORD *)(dword_6A0D8 + 52) != *(_DWORD *)(dword_6A0D8 + 56) )
          {
            *(_DWORD *)(dword_6A0D8 + 60) += *(_DWORD *)(*(_DWORD *)dword_6A0D8 + 16);
            do
            {
              v45 = dword_6A0D8;
              v46 = *(_DWORD *)(dword_6A0D8 + 60);
              v47 = *(_DWORD *)(dword_6A0D8 + 64);
              if ( v46 < v47 )
                break;
              v48 = *(_DWORD *)(dword_6A0D8 + 52);
              v49 = v46 - v47;
              v50 = *(_DWORD *)(dword_6A0D8 + 56);
              *(_DWORD *)(dword_6A0D8 + 60) = v49;
              *(_DWORD *)(v45 + 52) = v50 <= v48 ? v48 - 1 : v48 + 1;
            }
            while ( *(_DWORD *)(dword_6A0D8 + 52) != *(_DWORD *)(dword_6A0D8 + 56) );
            if ( (*(_BYTE *)(dword_6A0D8 + 48) & 7) == 0 )
              sub_48CC0(a1: dword_6A0D8);
          }
          if ( *(_DWORD *)(dword_6A0D8 + 68) != *(_DWORD *)(dword_6A0D8 + 72) )
          {
            *(_DWORD *)(dword_6A0D8 + 76) += *(_DWORD *)(*(_DWORD *)dword_6A0D8 + 16);
            do
            {
              v51 = dword_6A0D8;
              v52 = *(_DWORD *)(dword_6A0D8 + 76);
              v53 = *(_DWORD *)(dword_6A0D8 + 80);
              if ( v52 < v53 )
                break;
              v54 = *(_DWORD *)(dword_6A0D8 + 68);
              v55 = v52 - v53;
              v56 = *(_DWORD *)(dword_6A0D8 + 72);
              *(_DWORD *)(dword_6A0D8 + 76) = v55;
              *(_DWORD *)(v51 + 68) = v56 <= v54 ? v54 - 1 : v54 + 1;
            }
            while ( *(_DWORD *)(dword_6A0D8 + 68) != *(_DWORD *)(dword_6A0D8 + 72) );
          }
        }
      }
      --dword_6A0E0;
      dword_6A0D8 += 1748;
    }
    if ( a1[106] > 0 )
    {
      v59 = *((_WORD *)a1 + 212);
      sub_3DA33(a1: (int)v58, a2: *a1, a3: 1282, a4: (int)v58, a5: 0);
      a1[106] = 0;
      a1[107] = 0;
    }
    dword_61124 = 0;
  }
}
