// sub_5012A  @0x5012A-0x50296
// Hex-Rays decompilation, verbatim.
int __usercall sub_5012A@<eax>(__int64 a1@<edx:eax>, int a2@<ecx>, unsigned __int64 a3@<0:ebx, 4:esi>)
{
  _BOOL1 v3; // cf
  unsigned __int16 v4; // si
  int v5; // ecx
  unsigned int v8; // ebp
  int v9; // edi
  int v10; // ecx
  unsigned __int16 v11; // di
  _BOOL1 v12; // cf
  int v13; // ecx
  int v14; // et1
  int v15; // et2
  int v16; // edi
  int v17; // ebx
  char v18; // ch
  int v19; // ebx
  int v20; // edi
  char v21; // cf
  char v22; // tt
  int v23; // ett
  int v24; // ett
  __int16 v25; // bp
  int v26; // et2
  _BOOL1 v27; // cf
  int v28; // eax
  _BOOL1 v29; // tt
  bool v30; // ett
  int v31; // ett
  int v33; // [esp-Ch] [ebp-Ch]

  if ( a1 == 0 )
  {
    v3 = __CFADD__(WORD2(a3), WORD2(a3));
    v4 = 2 * WORD2(a3);
    if ( v4 == 0 )
    {
      LODWORD(a1) = a3;
      return a1;
    }
    WORD2(a3) = (v4 >> 1) | (v3 << 15);
  }
  if ( a2 != 0 || __PAIR64__(a3, 0) != (HIDWORD(a3) & 0x7FFF0000) )
  {
    v5 = HIDWORD(a3);
    HIDWORD(a3) = a2;
    v8 = (v5 >> 16) & 0x80007FFF;
    v9 = __ROL4__(((int)__ROL4__(v5, 16) >> 16) & 0x80007FFF, 16);
    v10 = __ROL4__(v8, 16);
    LOWORD(v10) = v9 + v10;
    v11 = __ROL4__(v9, 16);
    v13 = __ROL4__(v10, 16);
    v12 = (unsigned __int16)v13 < v11;
    LOWORD(v13) = v13 - v11;
    if ( (_WORD)v13 == 0 )
      goto LABEL_12;
    if ( v12 )
    {
      LOWORD(v8) = v11;
      LOWORD(v13) = -(__int16)v13;
      v14 = a1;
      LODWORD(a1) = a3;
      LODWORD(a3) = v14;
      v15 = HIDWORD(a1);
      HIDWORD(a1) = HIDWORD(a3);
      HIDWORD(a3) = v15;
    }
    if ( (unsigned __int16)v13 > 0x40u )
    {
      LODWORD(a1) = a3;
    }
    else
    {
LABEL_12:
      BYTE1(v13) = 0;
      if ( v13 < 0 )
      {
        BYTE1(v13) = -1;
        LODWORD(a3) = -(int)a3;
        HIDWORD(a3) = -HIDWORD(a3) - ((_DWORD)a3 != 0);
      }
      v16 = 0;
      if ( (_BYTE)v13 != 0 )
      {
        v33 = a3;
        v17 = 0;
        if ( (unsigned __int8)v13 >= 0x20u )
        {
          LOBYTE(v17) = (_DWORD)a1 != 0;
          v16 = v17;
          if ( (_BYTE)v13 == 64 )
          {
            v16 = HIDWORD(a1) | v17;
            HIDWORD(a1) = 0;
          }
          a1 = HIDWORD(a1);
        }
        v16 |= __PAIR64__(a1, 0) >> v13;
        LODWORD(a1) = (unsigned __int64)a1 >> v13;
        HIDWORD(a1) = (unsigned __int64)HIDWORD(a1) >> v13;
        LODWORD(a3) = v33;
      }
      v3 = __CFADD__(a3, a1);
      a1 += a3;
      v18 = v3 + BYTE1(v13);
      if ( v18 < 0 )
      {
        if ( (_BYTE)v13 == 64 )
          a1 += (v16 & 0x7FFFFFFF) != 0;
        a1 = -a1;
        v18 = 0;
      }
      v19 = a1;
      LOBYTE(v19) = v18 | a1;
      if ( (HIDWORD(a1) | v19) != 0 && (_WORD)v8 != 0 )
      {
        if ( v18 != 0 )
        {
LABEL_30:
          v25 = v8 + 1;
          if ( v25 == 0x7FFF )
            goto LABEL_38;
          v3 = BYTE4(a1) & 1;
          HIDWORD(a1) = (HIDWORD(a1) >> 1) | 0x80000000;
          v26 = v3 << 31;
          v3 = a1 & 1;
          LODWORD(a1) = ((unsigned int)a1 >> 1) | v26;
          if ( v3 )
          {
            v27 = __CFADD__(v16, v16);
            if ( 2 * v16 == 0 )
            {
              v28 = __ROR4__(a1, 1);
              v29 = __CFSHL__(v28, 1);
              LODWORD(a1) = __ROL4__(v28, 1);
              v27 = v29;
            }
            v30 = v27;
            v3 = __CFADD__(v27, (_DWORD)a1);
            LODWORD(a1) = v30 + a1;
            v31 = v3;
            v3 = __CFADD__(v3, HIDWORD(a1));
            HIDWORD(a1) += v31;
            if ( v3 )
            {
              LODWORD(a1) = a1 >> 1;
              if ( v25 == 32766 )
LABEL_38:
                LODWORD(a1) = 0;
            }
          }
        }
        else
        {
          v20 = __ROL4__(v16, 1);
          v22 = v20 & 1;
          v16 = __ROR4__(v20, 1);
          v21 = v22;
          while ( 1 )
          {
            LOWORD(v8) = v8 - 1;
            if ( (_WORD)v8 == 0 )
              break;
            v23 = v21 + (_DWORD)a1;
            v3 = __CFADD__(v21, (_DWORD)a1) | __CFADD__((_DWORD)a1, v23);
            LODWORD(a1) = a1 + v23;
            v24 = v3 + HIDWORD(a1);
            v21 = __CFADD__(v3, HIDWORD(a1)) | __CFADD__(HIDWORD(a1), v24);
            HIDWORD(a1) += v24;
            if ( v21 )
              goto LABEL_30;
          }
        }
      }
    }
  }
  return a1;
}
