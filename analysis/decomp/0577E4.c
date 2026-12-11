// sub_577E4  @0x577E4-0x579D0
// Hex-Rays decompilation, verbatim.
char __usercall sub_577E4@<al>(int a1@<edx>, _DWORD *a2@<ebp>, unsigned __int8 *a3@<edi>, _BYTE *a4@<esi>)
{
  int *v4; // eax
  int v5; // ebx
  unsigned int v6; // ecx
  int v7; // eax
  int v8; // edx
  int v9; // ecx
  unsigned int v10; // ecx
  __int16 v11; // bx
  unsigned int v12; // eax
  char v13; // cl
  _BOOL1 v14; // cf
  int v15; // edx
  _BYTE *v16; // edi
  int v17; // edx
  _BYTE *v18; // edi

  dword_70030 = a1;
  v4 = (int *)a2[7];
  word_70050 = *((_WORD *)v4 + 6);
  word_70052 = *((_WORD *)v4 + 8);
  a2[2] = v4[2];
  v5 = *v4;
  v6 = v4[1];
  v7 = 9216;
  v8 = 0;
  if ( v6 > 8 )
  {
    v6 = 16 - v6;
    v7 = 0;
    v8 = 9216;
  }
  v9 = v5 + (v6 << 10);
  a2[3] = v9 + v7;
  a2[4] = v9 + v8;
  a2[5] = 986895;
  a2[6] = 0xFFFF;
  v10 = 0;
  do
  {
    v11 = word_70024;
    do
    {
      while ( 1 )
      {
        while ( 1 )
        {
          LOBYTE(v12) = *a4++;
          v13 = 2 * v12;
          if ( (v12 & 0x80u) != 0 )
            break;
          v14 = __CFSHL__(v13, 1);
          LOBYTE(v10) = 4 * v12;
          if ( v14 )
          {
            LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
            v11 = v11 - v10 - v10;
            v12 = (unsigned __int8)*a4++;
            if ( (__int16)v12 >= word_70050 && (__int16)v12 <= word_70052 )
            {
              v17 = *(_DWORD *)(a2[3] + 4 * v12);
              a2[7] = v17;
              do
              {
                v18 = a3 + 1;
                LOBYTE(v12) = *(_BYTE *)(a2[2]
                                       + (a2[6]
                                        & a2[5]
                                        & ((unsigned int)(v17 + *(_DWORD *)(a2[4] + 4 * (unsigned __int8)*v18)) >> 4)
                                        | ((a2[5]
                                          & ((unsigned int)(v17 + *(_DWORD *)(a2[4] + 4 * (unsigned __int8)*v18)) >> 4)) >> 12)));
                *v18 = v12;
                a3 = v18 + 1;
                v17 = a2[7];
                --v10;
              }
              while ( v10 != 0 );
            }
            else
            {
              do
              {
                v16 = a3 + 1;
                *v16 = v12;
                a3 = v16 + 1;
                --v10;
              }
              while ( v10 != 0 );
            }
            if ( v11 == 0 )
              goto LABEL_31;
          }
          else
          {
            LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
            v11 -= v10;
            v12 = (unsigned __int8)*a4++;
            if ( (__int16)v12 >= word_70050 && (__int16)v12 <= word_70052 )
            {
              v15 = *(_DWORD *)(a2[3] + 4 * v12);
              a2[7] = v15;
              do
              {
                LOBYTE(v12) = *(_BYTE *)(a2[2]
                                       + (a2[6] & a2[5] & ((unsigned int)(v15 + *(_DWORD *)(a2[4] + 4 * *a3)) >> 4)
                                        | ((a2[5] & ((unsigned int)(v15 + *(_DWORD *)(a2[4] + 4 * *a3)) >> 4)) >> 12)));
                *a3++ = v12;
                v15 = a2[7];
                --v10;
              }
              while ( v10 != 0 );
            }
            else
            {
              memset(a3, v12, v10);
              a3 += v10;
              v10 = 0;
            }
            if ( v11 == 0 )
              goto LABEL_31;
          }
        }
        v14 = __CFSHL__(v13, 1);
        LOBYTE(v10) = 4 * v12;
        if ( !v14 )
          break;
        LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
        a3 += v10;
        v11 -= v10;
        if ( v11 == 0 )
          goto LABEL_31;
      }
      LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
      v11 -= v10;
      do
      {
        v12 = (unsigned __int8)*a4++;
        if ( (__int16)v12 >= word_70050 && (__int16)v12 <= word_70052 )
        {
          v12 = a2[5] & ((unsigned int)(*(_DWORD *)(a2[3] + 4 * v12) + *(_DWORD *)(a2[4] + 4 * *a3)) >> 4);
          LOBYTE(v12) = *(_BYTE *)(a2[2] + (a2[6] & v12 | (v12 >> 12)));
        }
        *a3++ = v12;
        --v10;
      }
      while ( v10 != 0 );
    }
    while ( v11 != 0 );
LABEL_31:
    a3 += dword_70030;
    --word_70022;
  }
  while ( word_70022 != 0 );
  return v12;
}
