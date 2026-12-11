// __prtf  @0x4C193-0x4C44A
// Hex-Rays decompilation, verbatim.
int __cdecl _prtf(int a1, _BYTE *a2, int *a3, void (__cdecl *a4)(int *, int))
{
  int v5; // edx
  char *v6; // edi
  char v7; // al
  int v8; // eax
  _DWORD *v9; // esi
  int v10; // ebp
  _DWORD *v11; // esi
  int v12; // esi
  int v13; // ecx
  _WORD *v14; // esi
  int v15; // eax
  int v16; // ebp
  int v17; // ecx
  unsigned __int8 *v18; // esi
  unsigned __int8 *i; // ebp
  unsigned __int8 v20; // ch
  int v21; // eax
  int v22; // eax
  int v23; // eax
  int v24; // eax
  int v25; // eax
  int v27; // [esp-4h] [ebp-64h]
  int v28; // [esp-4h] [ebp-64h]
  int v29; // [esp-4h] [ebp-64h]
  _BYTE v30[40]; // [esp+0h] [ebp-60h] BYREF
  int v31; // [esp+28h] [ebp-38h] BYREF
  int v32; // [esp+2Ch] [ebp-34h]
  int v33; // [esp+30h] [ebp-30h]
  int v34; // [esp+34h] [ebp-2Ch]
  int v35; // [esp+38h] [ebp-28h]
  char v36; // [esp+3Ch] [ebp-24h]
  char v37; // [esp+3Dh] [ebp-23h]
  unsigned __int8 v38; // [esp+3Eh] [ebp-22h]
  char v39; // [esp+3Fh] [ebp-21h] BYREF
  void (__cdecl *v40)(int *, int); // [esp+44h] [ebp-1Ch]
  _BYTE v41[24]; // [esp+48h] [ebp-18h] BYREF

  v41[0] = 0;
  v36 = 0;
  LOBYTE(v5) = 0;
  v40 = a4;
  v35 = 0;
  v31 = a1;
  while ( 1 )
  {
    BYTE1(v5) = *a2;
    if ( *a2 == 0 )
      return v35;
    if ( BYTE1(v5) == 37 )
    {
      v6 = (char *)getprintspecs(a1: a2 + 1, a2: a3, a3: &v31);
      v7 = *v6;
      a2 = v6 + 1;
      v37 = v7;
      if ( v7 == 0 )
        return v35;
      if ( v7 == 110 )
      {
        if ( (v36 & 0x20) != 0 )
        {
          if ( v36 < 0 )
          {
            v8 = *a3 + 8;
            *a3 = v8;
            v9 = *(_DWORD **)(v8 - 8);
            __ES__ = *(_WORD *)(v8 - 8 + 4);
            goto LABEL_7;
          }
          if ( (v36 & 0x40) != 0 )
          {
            v10 = *a3 + 4;
            *a3 = v10;
            v11 = *(_DWORD **)(v10 - 4);
            goto LABEL_11;
          }
LABEL_10:
          v12 = *a3 + 4;
          *a3 = v12;
          v11 = *(_DWORD **)(v12 - 4);
          goto LABEL_11;
        }
        if ( (v36 & 0x10) != 0 )
        {
          if ( v36 >= 0 )
          {
            if ( (v36 & 0x40) != 0 )
            {
              v5 = *a3 + 4;
              *a3 = v5;
              v14 = *(_WORD **)(v5 - 4);
            }
            else
            {
              v15 = *a3 + 4;
              *a3 = v15;
              v14 = *(_WORD **)(v15 - 4);
            }
            *v14 = v35;
          }
          else
          {
            v13 = *a3 + 8;
            *a3 = v13;
            *MK_FP(*(_WORD *)(v13 - 8 + 4), *(_DWORD *)(v13 - 8)) = v35;
          }
        }
        else if ( v36 >= 0 )
        {
          if ( (v36 & 0x40) != 0 )
            goto LABEL_10;
          v17 = *a3 + 4;
          *a3 = v17;
          v11 = *(_DWORD **)(v17 - 4);
LABEL_11:
          *v11 = v35;
        }
        else
        {
          v16 = *a3 + 8;
          *a3 = v16;
          v9 = *(_DWORD **)(v16 - 8);
          __ES__ = *(_WORD *)(v16 - 8 + 4);
LABEL_7:
          *v9 = v35;
        }
      }
      else
      {
        v18 = (unsigned __int8 *)formstring(a1: v30, a2: a3, a3: &v31, a4: v41);
        __ES__ = v5;
        if ( (v36 & 8) == 0 && v38 == 32 )
        {
          while ( --v32 >= 0 )
            v40(a1: &v31, a2: v38);
        }
        for ( i = (unsigned __int8 *)&v39; ; ++i )
        {
          v20 = *i;
          if ( *i == 0 )
            break;
          v40(a1: &v31, a2: v20);
        }
        while ( 1 )
        {
          v21 = v34--;
          if ( v21 == 0 )
            break;
          v40(a1: &v31, a2: 48);
        }
        if ( (v36 & 8) == 0 && v38 != 32 )
        {
          while ( --v32 >= 0 )
            v40(a1: &v31, a2: v38);
        }
        LOBYTE(v5) = v37;
        if ( v37 == 115 || v37 == 83 )
        {
          if ( (v36 & 0x20) != 0 )
          {
            while ( 1 )
            {
              v22 = v33;
              LOBYTE(v5) = --v33;
              if ( v22 == 0 )
                break;
              v27 = *v18;
              v18 += 2;
              v40(a1: &v31, a2: v27);
            }
          }
          else
          {
            while ( 1 )
            {
              v23 = v33--;
              if ( v23 == 0 )
                break;
              v28 = *v18++;
              v40(a1: &v31, a2: v28);
            }
          }
        }
        else
        {
          while ( 1 )
          {
            v24 = v33--;
            if ( v24 == 0 )
              break;
            v29 = *v18++;
            v40(a1: &v31, a2: v29);
          }
        }
        if ( (v36 & 8) != 0 && v32 > 0 )
        {
          while ( 1 )
          {
            v25 = v32--;
            if ( v25 == 0 )
              break;
            v40(a1: &v31, a2: 32);
          }
        }
      }
    }
    else
    {
      ++a2;
      v40(a1: &v31, a2: BYTE1(v5));
    }
  }
}
