// formstring  @0x4C7A4-0x4CC4F
// Hex-Rays decompilation, verbatim.
void __usercall formstring(int a1@<ebp>, int a2, int *a3, int a4, int a5)
{
  _BYTE *v5; // edi
  int v6; // esi
  int v7; // edx
  _BOOL1 v8; // zf
  char v9; // dl
  int v10; // ebp
  int v11; // ecx
  int v12; // ecx
  _BOOL1 v13; // zf
  int v14; // edx
  int v15; // eax
  int v16; // eax
  _BOOL1 v17; // zf
  char v18; // dl
  int v19; // edx
  int v20; // ebp
  int v21; // edx
  char v22; // dh
  int v23; // edi
  int v24; // esi
  int v25; // ecx
  char v26; // al
  char v27; // ch
  char v28; // al
  int v29; // ebp
  int v30; // ecx
  int v31; // ebp
  int v32; // ecx
  int v33; // ebp
  char v34; // al
  char v35; // al
  char v36; // dh
  int v37; // ebp
  char v38; // dl
  int v39; // edx
  int v40; // [esp-4h] [ebp-20h]
  int v41; // [esp+0h] [ebp-1Ch]
  __int16 v42; // [esp+4h] [ebp-18h]

  v5 = (_BYTE *)a2;
  v42 = __DS__;
  v6 = a2;
  v41 = 1;
  LOWORD(v7) = *(unsigned __int8 *)(a4 + 21);
  *(_DWORD *)(a4 + 12) = 0;
  if ( (unsigned __int8)v7 < 0x69u )
  {
    if ( (unsigned __int8)v7 < 0x58u )
      goto LABEL_21;
    if ( (unsigned __int8)v7 > 0x58u )
    {
      if ( (_BYTE)v7 != 100 )
        goto LABEL_21;
      goto LABEL_19;
    }
    goto LABEL_13;
  }
  if ( (unsigned __int8)v7 <= 0x69u )
    goto LABEL_19;
  if ( (unsigned __int8)v7 < 0x75u )
  {
    v8 = (_BYTE)v7 == 111;
  }
  else
  {
    if ( (unsigned __int8)v7 <= 0x75u )
    {
LABEL_13:
      v9 = *(_BYTE *)(a4 + 20);
      if ( (v9 & 0x20) != 0 )
      {
        v7 = *a3 + 4;
        *a3 = v7;
        a1 = *(_DWORD *)(v7 - 4);
      }
      else if ( (v9 & 0x10) != 0 )
      {
        v10 = *a3 + 4;
        *a3 = v10;
        a1 = *(unsigned __int16 *)(v10 - 4);
      }
      else
      {
        v11 = *a3 + 4;
        *a3 = v11;
        a1 = *(_DWORD *)(v11 - 4);
      }
      *(_BYTE *)(a4 + 20) &= 0xF9u;
LABEL_19:
      if ( *(_DWORD *)(a4 + 8) != -1 )
        *(_BYTE *)(a4 + 22) = 32;
LABEL_21:
      LOBYTE(v7) = *(_BYTE *)(a4 + 21);
      v12 = 10;
      if ( (unsigned __int8)v7 >= 0x65u )
      {
        if ( (unsigned __int8)v7 <= 0x65u )
          goto LABEL_54;
        if ( (unsigned __int8)v7 >= 0x6Fu )
        {
          if ( (unsigned __int8)v7 <= 0x6Fu )
          {
            if ( (*(_BYTE *)(a4 + 20) & 1) != 0 )
            {
              *(_BYTE *)a2 = 48;
              v5 = (_BYTE *)(a2 + 1);
            }
            ltoa(a1, a2: v5, a3: 8);
            v17 = *(_DWORD *)(a4 + 8) == 0;
            goto LABEL_64;
          }
          if ( (unsigned __int8)v7 >= 0x73u )
          {
            if ( (unsigned __int8)v7 > 0x73u )
            {
              if ( (unsigned __int8)v7 >= 0x75u )
              {
                if ( (unsigned __int8)v7 <= 0x75u )
                {
LABEL_91:
                  ultoa(a1, a2, a3: v12);
                  if ( *(_BYTE *)(a4 + 21) == 88 )
                    zupstr(a1: a2);
                  goto LABEL_63;
                }
                if ( (_BYTE)v7 != 120 )
                  goto LABEL_103;
LABEL_87:
                if ( (*(_BYTE *)(a4 + 20) & 1) != 0 && a1 != 0 )
                {
                  *(_BYTE *)(a4 + 23) = 48;
                  v28 = *(_BYTE *)(a4 + 21);
                  *(_BYTE *)(a4 + 25) = 0;
                  *(_BYTE *)(a4 + 24) = v28;
                }
                v12 = 16;
                goto LABEL_91;
              }
              goto LABEL_103;
            }
LABEL_69:
            v22 = *(_BYTE *)(a4 + 20);
            if ( v22 >= 0 )
            {
              if ( (v22 & 0x40) == 0 )
              {
                v25 = *a3 + 4;
                *a3 = v25;
                v6 = *(_DWORD *)(v25 - 4);
                if ( v6 == 0 )
                  v6 = a5;
                goto LABEL_79;
              }
              v24 = *a3 + 4;
              *a3 = v24;
              v6 = *(_DWORD *)(v24 - 4);
              if ( v6 != 0 )
              {
LABEL_79:
                v42 = __DS__;
                goto LABEL_80;
              }
            }
            else
            {
              v23 = *a3 + 8;
              *a3 = v23;
              v6 = *(_DWORD *)(v23 - 8);
              if ( v6 != 0 || *(_WORD *)(v23 - 4) != 0 )
              {
                v42 = *(_WORD *)(v23 - 4);
LABEL_80:
                v26 = *(_BYTE *)(a4 + 21);
                v27 = *(_BYTE *)(a4 + 20) & 0xF9;
                v41 = 0;
                *(_BYTE *)(a4 + 20) = v27;
                if ( v26 == 83 )
                {
                  if ( (v27 & 0x20) != 0 )
                  {
                    v15 = (unsigned __int16)*MK_FP(v42, v6);
                    v6 += 2;
                  }
                  else
                  {
                    v15 = (unsigned __int8)*MK_FP(v42, v6++);
                  }
LABEL_104:
                  if ( v41 == 0 )
                    goto LABEL_115;
                  if ( *MK_FP(v42, v6) == 45 )
                  {
                    *(_BYTE *)(a4 + 24) = 0;
                    --v15;
                    *(_BYTE *)(a4 + 23) = 45;
                    goto LABEL_112;
                  }
                  v36 = *(_BYTE *)(a4 + 20);
                  if ( (v36 & 2) != 0 )
                  {
                    *(_BYTE *)(a4 + 23) = 32;
                  }
                  else
                  {
                    if ( (v36 & 4) == 0 )
                      goto LABEL_112;
                    *(_BYTE *)(a4 + 23) = 43;
                  }
                  *(_BYTE *)(a4 + 24) = 0;
LABEL_112:
                  v37 = *(_DWORD *)(a4 + 8);
                  if ( v15 <= v37 )
                    *(_DWORD *)(a4 + 12) = v37 - v15;
                  else
                    *(_DWORD *)(a4 + 8) = v15;
LABEL_115:
                  if ( *(_BYTE *)(a4 + 22) == 42 )
                  {
                    v38 = *(_BYTE *)(a4 + 20);
                    *(_BYTE *)(a4 + 23) = 0;
                    *(_BYTE *)(a4 + 20) = v38 & 0xF9;
                  }
                  v39 = *(_DWORD *)(a4 + 8);
                  if ( (v39 == -1 || v15 < v39) && *(_BYTE *)(a4 + 21) != 99 )
                    *(_DWORD *)(a4 + 8) = v15;
                  *(_DWORD *)(a4 + 4) -= *(_DWORD *)(a4 + 12)
                                       + *(_DWORD *)(a4 + 8)
                                       + far_strlen(a1: a4 + 23, a2: __DS__, a3: -1);
                  JUMPOUT(0x4C444);
                }
                if ( (v27 & 0x20) != 0 )
                {
                  far_other_strlen(a1: v6, a2: v42, a3: *(_DWORD *)(a4 + 8));
                  goto LABEL_104;
                }
                v40 = *(_DWORD *)(a4 + 8);
LABEL_68:
                v15 = far_strlen(a1: v6, a2: v42, a3: v40);
                goto LABEL_104;
              }
            }
            v6 = a5;
            goto LABEL_79;
          }
          if ( (_BYTE)v7 != 112 )
            goto LABEL_103;
LABEL_93:
          if ( *(_DWORD *)(a4 + 4) == 0 )
          {
            if ( *(char *)(a4 + 20) >= 0 )
              *(_DWORD *)(a4 + 4) = 8;
            else
              *(_DWORD *)(a4 + 4) = 13;
          }
          *(_BYTE *)(a4 + 20) &= 0xF9u;
          v29 = *a3 + 4;
          *a3 = v29;
          v30 = v29;
          v31 = *(_DWORD *)(v29 - 4);
          if ( *(char *)(a4 + 20) >= 0 )
          {
            fmt4hex(a1: v31, (const char *)a2, a3: 8);
          }
          else
          {
            v32 = v30 + 4;
            *a3 = v32;
            fmt4hex(a1: (unsigned __int16)*(_DWORD *)(v32 - 4), (const char *)a2, a3: 4);
            *(_BYTE *)(a2 + 4) = 58;
            fmt4hex(a1: v31, a2: (const char *)(a2 + 5), a3: 8);
          }
          if ( *(_BYTE *)(a4 + 21) == 80 )
            zupstr(a1: a2);
          goto LABEL_67;
        }
        if ( (unsigned __int8)v7 >= 0x67u )
        {
          if ( (unsigned __int8)v7 > 0x67u )
          {
            if ( (_BYTE)v7 != 105 )
              goto LABEL_103;
            goto LABEL_58;
          }
LABEL_54:
          float_format();
          v6 = v16;
          v42 = v7;
          v15 = far_strlen(a1: v16, a2: v7, a3: -1);
          goto LABEL_104;
        }
LABEL_52:
        if ( (*(_BYTE *)(a4 + 20) & 0x10) != 0 )
        {
          v14 = *a3 + 4;
          *a3 = v14;
          FixedPoint_Format(a1: (_BYTE *)a2, a2: *(_DWORD *)(v14 - 4), a3: a4);
          v42 = __DS__;
          v6 = a2;
          v15 = far_strlen(a1: a2, a2: __DS__, a3: -1);
          goto LABEL_104;
        }
        goto LABEL_54;
      }
      if ( (unsigned __int8)v7 >= 0x50u )
      {
        if ( (unsigned __int8)v7 <= 0x50u )
          goto LABEL_93;
        if ( (unsigned __int8)v7 < 0x58u )
        {
          if ( (_BYTE)v7 != 83 )
            goto LABEL_103;
          goto LABEL_69;
        }
        if ( (unsigned __int8)v7 <= 0x58u )
          goto LABEL_87;
        if ( (unsigned __int8)v7 < 0x63u )
        {
LABEL_103:
          *(_DWORD *)(a4 + 4) = 0;
          v35 = *(_BYTE *)(a4 + 21);
          *(_BYTE *)(a2 + 1) = 0;
          *(_BYTE *)a2 = v35;
          v15 = 1;
          *(_BYTE *)(a4 + 20) &= 0xF9u;
          *(_DWORD *)(a4 + 8) = 1;
          v41 = 0;
          goto LABEL_104;
        }
        if ( (unsigned __int8)v7 <= 0x63u )
        {
          v33 = *a3 + 4;
          *a3 = v33;
          v34 = *(_BYTE *)(v33 - 4);
          *(_BYTE *)(a2 + 1) = 0;
          *(_BYTE *)a2 = v34;
          *(_DWORD *)(a4 + 8) = 1;
          v41 = 0;
          v15 = 1;
          *(_BYTE *)(a4 + 20) &= 0xF9u;
          goto LABEL_104;
        }
LABEL_58:
        v18 = *(_BYTE *)(a4 + 20);
        if ( (v18 & 0x20) != 0 )
        {
          v19 = *a3 + 4;
          *a3 = v19;
          ltoa(a1: *(_DWORD *)(v19 - 4), a2, a3: 10);
        }
        else if ( (v18 & 0x10) != 0 )
        {
          v20 = *a3 + 4;
          *a3 = v20;
          ltoa(a1: *(__int16 *)(v20 - 4), a2, a3: 10);
        }
        else
        {
          v21 = *a3 + 4;
          *a3 = v21;
          itoa(a1: *(_DWORD *)(v21 - 4), a2, a3: 10);
        }
LABEL_63:
        v17 = *(_DWORD *)(a4 + 8) == 0;
LABEL_64:
        if ( v17 && *v5 == 48 )
          *(_BYTE *)a2 = 0;
LABEL_67:
        v40 = -1;
        goto LABEL_68;
      }
      if ( (unsigned __int8)v7 < 0x46u )
      {
        v13 = (_BYTE)v7 == 69;
      }
      else
      {
        if ( (unsigned __int8)v7 <= 0x46u )
          goto LABEL_52;
        v13 = (_BYTE)v7 == 71;
      }
      if ( !v13 )
        goto LABEL_103;
      goto LABEL_54;
    }
    v8 = (_BYTE)v7 == 120;
  }
  if ( !v8 )
    goto LABEL_21;
  goto LABEL_13;
}
