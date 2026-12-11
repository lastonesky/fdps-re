// sub_21620  @0x21620-0x21DFB
// Hex-Rays decompilation, verbatim.
int __usercall sub_21620@<eax>(int a1@<eax>, const char *a2)
{
  int v2; // eax
  _BYTE *v3; // ebx
  _DWORD v5[20]; // [esp+4h] [ebp-A8h] BYREF
  _BYTE v6[40]; // [esp+54h] [ebp-58h] BYREF
  int v7; // [esp+7Ch] [ebp-30h]
  _DWORD *v8; // [esp+80h] [ebp-2Ch]
  int v9; // [esp+84h] [ebp-28h]
  int v10; // [esp+88h] [ebp-24h]
  int i; // [esp+8Ch] [ebp-20h]
  int v12; // [esp+90h] [ebp-1Ch]
  int v13; // [esp+94h] [ebp-18h]
  int v14; // [esp+98h] [ebp-14h]
  int v15; // [esp+9Ch] [ebp-10h] BYREF
  _BYTE *v16; // [esp+A0h] [ebp-Ch]
  unsigned __int8 v17; // [esp+A4h] [ebp-8h]
  char v18; // [esp+A8h] [ebp-4h]

  v18 = 1;
  v9 = 0;
  v10 = 0;
  sub_2D8E0(a1);
  v12 = dword_69CF4;
  v8 = sub_39820(a1: (int)aIconaniVfs);
  if ( v8 == nullptr )
  {
    printf(a1: "file not found: '%s'\n", aIconaniVfs);
    sub_56510();
  }
  v2 = sub_39940(a1: a2, a2: (int)v8);
  v7 = v2;
  if ( v2 != 0 )
  {
    while ( 1 )
    {
      if ( v18 == 0 )
      {
        free(a1: v7);
        goto LABEL_80;
      }
      sub_56523(a1: v2);
      dword_69CD0 = 0;
      v2 = v9 + v7;
      v17 = *(_BYTE *)(v9 + v7);
      LOBYTE(v2) = v17;
      if ( v17 < 0xCu )
      {
        if ( v17 < 6u )
        {
          if ( v17 < 3u )
          {
            if ( v17 != 0 )
            {
              if ( v17 <= 1u )
                v2 = sub_21F30(a1: v7, a2: v9);
              else
                v2 = sub_220D0(a1: v7, a2: v9);
              v9 = v2;
            }
            else
            {
LABEL_78:
              v18 = 0;
            }
          }
          else if ( v17 <= 3u )
          {
            v2 = sub_1FF30(
                   a1: dword_60124,
                   a2: *(unsigned __int8 *)(v9 + v7 + 1),
                   a3: 655360,
                   a4: 320,
                   a5: 208,
                   a6: 0,
                   a7: 109);
            v9 += 2;
          }
          else if ( v17 <= 4u )
          {
            if ( *(unsigned __int8 *)(v9 + v7 + 1) == 255 )
              v2 = sub_23800(a1: dword_69CF4, a2: v14, a3: *(_BYTE *)(v9 + v7 + 2));
            else
              v2 = sub_23800(a1: dword_69CF4, a2: *(unsigned __int8 *)(v9 + v7 + 1), a3: *(_BYTE *)(v9 + v7 + 2));
            v9 += 3;
          }
          else
          {
            v2 = sub_21E00(a1: v7, a2: v9);
            v9 = v2;
          }
        }
        else if ( v17 <= 6u )
        {
          sprintf(a1: v6, a2: "Icon%04d.saf", *(unsigned __int8 *)(v9 + v7 + 1));
          sub_293D0(a1: v8, a2: v6, a3: &v15);
          sub_22290(a1: v15);
          v2 = free(a1: v15);
          v9 += 2;
        }
        else if ( v17 < 9u )
        {
          if ( v17 <= 7u )
          {
            i = *(unsigned __int8 *)(v9 + v7 + 1);
            if ( i == 255 )
              i = -1;
            v2 = sub_30960(a1: i);
            v9 += 2;
          }
          else
          {
            v2 = sprintf(a1: v6, a2: "Icon%04d.wav", *(unsigned __int8 *)(v9 + v7 + 1));
            if ( v10 < 20 )
            {
              sub_293D0(a1: v8, a2: v6, a3: &v5[v10]);
              sub_30790(a1: v5[v10], a2: 1, a3: -1, a4: -1);
              v2 = v10++;
            }
            v9 += 2;
          }
        }
        else if ( v17 <= 9u )
        {
          v2 = sub_221B0(a1: v7, a2: v9);
          v9 = v2;
        }
        else if ( v17 <= 0xAu )
        {
          v2 = *(unsigned __int8 *)(v9 + v7 + 1);
          if ( v2 < dword_60150 )
          {
            v16 = (_BYTE *)sub_2CFA0(a1: *(unsigned __int8 *)(v9 + v7 + 1));
            *v16 = *(_BYTE *)(v9 + v7 + 2);
            v16[1] = *(_BYTE *)(v9 + v7 + 3);
            v2 = (int)v16;
            v16[3] = *(_BYTE *)(v9 + v7 + 4);
          }
          v9 += 5;
        }
        else
        {
          v2 = *(unsigned __int8 *)(v9 + v7 + 1);
          if ( v2 < dword_60150 )
          {
            v2 = sub_2CFA0(a1: *(unsigned __int8 *)(v9 + v7 + 1));
            v16 = (_BYTE *)v2;
            *(_BYTE *)(v2 + 5) |= 1u;
          }
          v9 += 2;
        }
      }
      else if ( v17 <= 0xCu )
      {
        v2 = *(unsigned __int8 *)(v9 + v7 + 1);
        if ( v2 < dword_60150 )
        {
          v16 = (_BYTE *)sub_2CFA0(a1: *(unsigned __int8 *)(v9 + v7 + 1));
          v16[5] &= ~1u;
          v2 = memset(a1: v16 + 34, a2: 0, a3: 6);
        }
        v9 += 2;
      }
      else if ( v17 < 0x12u )
      {
        if ( v17 < 0xFu )
        {
          if ( v17 <= 0xDu )
          {
            dword_69CE4 = 24 * *(unsigned __int8 *)(v9 + v7 + 1);
            dword_69CE0 = 24 * *(unsigned __int8 *)(v9 + v7 + 2);
            dword_69CD4 = dword_69CE4 + 24;
            v2 = dword_69CE0 + 24;
            dword_69CCC = dword_69CE0 + 24;
            v9 += 3;
          }
          else
          {
            v2 = sub_223E0(a1: *(unsigned __int8 *)(v9 + v7 + 1));
            v9 += 2;
          }
        }
        else if ( v17 <= 0xFu )
        {
          v2 = sub_22450(a1: *(unsigned __int8 *)(v9 + v7 + 1));
          v9 += 2;
        }
        else if ( v17 <= 0x10u )
        {
          v2 = sub_224C0(a1: v7, a2: v9);
          v9 = v2;
        }
        else
        {
          dword_69CF4 = *(unsigned __int8 *)(v9 + v7 + 1);
          v2 = sub_22720();
          v9 += 2;
        }
      }
      else if ( v17 <= 0x12u )
      {
        v16 = (_BYTE *)sub_2CFA0(a1: *(unsigned __int8 *)(v9 + v7 + 1));
        v2 = *(unsigned __int8 *)(v9 + v7 + 2);
        v3 = &v16[v2];
        LOBYTE(v2) = *(_BYTE *)(v9 + v7 + 3);
        v3[37] = v2;
        v9 += 4;
      }
      else if ( v17 < 0x15u )
      {
        if ( v17 <= 0x13u )
        {
          byte_640D8[*(unsigned __int8 *)(v9 + v7 + 1)] = *(_BYTE *)(v9 + v7 + 2);
          v9 += 3;
          v2 = sub_2E6A0();
        }
        else
        {
          v13 = *(__int16 *)(dword_69CB0[0] + 7);
          v16 = (_BYTE *)(dword_69CB0[0]
                        + 2 * (*(unsigned __int8 *)(v9 + v7 + 2) * v13 + *(unsigned __int8 *)(v9 + v7 + 1))
                        + 11);
          v2 = (int)v16;
          *(_WORD *)v16 = *(_WORD *)(v9 + v7 + 3);
          v9 += 5;
        }
      }
      else if ( v17 <= 0x15u )
      {
        v2 = sub_22F10(
               a1: (unsigned __int8 *)dword_643CC,
               a2: 0,
               a3: 255,
               a4: *(unsigned __int8 *)(v9 + v7 + 1),
               a5: *(unsigned __int8 *)(v9 + v7 + 2),
               a6: *(unsigned __int8 *)(v9 + v7 + 3));
        v9 += 4;
      }
      else if ( v17 < 0x62u )
      {
        if ( v17 != 97 )
          goto LABEL_78;
        for ( i = 0; i < 10; ++i )
        {
          dword_69CEC = 99;
          sub_1DD00(a1: 3);
        }
        sub_23950();
        v2 = v9++;
      }
      else if ( v17 <= 0x62u )
      {
        v2 = sub_10010(a1: *(unsigned __int8 *)(v9 + v7 + 1), a2: *(unsigned __int8 *)(v9 + v7 + 2));
        v9 += 3;
      }
      else
      {
        if ( v17 != 99 )
          goto LABEL_78;
        v14 = sub_225D0();
        v2 = v9++;
      }
    }
  }
  sub_56510();
LABEL_80:
  free(a1: v8);
  for ( i = 0; i < v10; ++i )
    free(a1: v5[i]);
  dword_69CD0 = 1;
  return dword_69CF4;
}
