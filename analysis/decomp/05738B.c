// sub_5738B  @0x5738B-0x57503
// Hex-Rays decompilation, verbatim.
char __usercall sub_5738B@<al>(int a1@<edx>, _DWORD *a2@<ebp>, char *a3@<edi>, char *a4@<esi>)
{
  int *v4; // eax
  int v5; // ebx
  unsigned int v6; // ecx
  int v7; // eax
  int v8; // edx
  int v9; // ecx
  int v10; // ecx
  __int16 v11; // bx
  char result; // al
  char v13; // cl
  _BOOL1 v14; // cf
  int v15; // eax
  int v16; // edx
  int v17; // eax
  int v18; // edx
  char *v19; // edi
  int v20; // eax
  unsigned int v21; // eax

  dword_70030 = a1;
  v4 = (int *)a2[7];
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
          result = *a4++;
          v13 = 2 * result;
          if ( result < 0 )
            break;
          v14 = __CFSHL__(v13, 1);
          LOBYTE(v10) = 4 * result;
          if ( v14 )
          {
            LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
            v11 = v11 - v10 - v10;
            v17 = (unsigned __int8)*a4++;
            v18 = *(_DWORD *)(a2[3] + 4 * v17);
            a2[7] = v18;
            do
            {
              v19 = a3 + 1;
              result = *(_BYTE *)(a2[2]
                                + (a2[6]
                                 & a2[5]
                                 & ((unsigned int)(v18 + *(_DWORD *)(a2[4] + 4 * (unsigned __int8)*v19)) >> 4)
                                 | ((a2[5] & ((unsigned int)(v18 + *(_DWORD *)(a2[4] + 4 * (unsigned __int8)*v19)) >> 4)) >> 12)));
              *v19 = result;
              a3 = v19 + 1;
              v18 = a2[7];
              --v10;
            }
            while ( v10 != 0 );
            if ( v11 == 0 )
              goto LABEL_21;
          }
          else
          {
            LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
            v11 -= v10;
            v15 = (unsigned __int8)*a4++;
            v16 = *(_DWORD *)(a2[3] + 4 * v15);
            a2[7] = v16;
            do
            {
              result = *(_BYTE *)(a2[2]
                                + (a2[6]
                                 & a2[5]
                                 & ((unsigned int)(v16 + *(_DWORD *)(a2[4] + 4 * (unsigned __int8)*a3)) >> 4)
                                 | ((a2[5] & ((unsigned int)(v16 + *(_DWORD *)(a2[4] + 4 * (unsigned __int8)*a3)) >> 4)) >> 12)));
              *a3++ = result;
              v16 = a2[7];
              --v10;
            }
            while ( v10 != 0 );
            if ( v11 == 0 )
              goto LABEL_21;
          }
        }
        v14 = __CFSHL__(v13, 1);
        LOBYTE(v10) = 4 * result;
        if ( !v14 )
          break;
        LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
        a3 += v10;
        v11 -= v10;
        if ( v11 == 0 )
          goto LABEL_21;
      }
      LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
      v11 -= v10;
      do
      {
        v20 = (unsigned __int8)*a4++;
        v21 = a2[5]
            & ((unsigned int)(*(_DWORD *)(a2[3] + 4 * v20) + *(_DWORD *)(a2[4] + 4 * (unsigned __int8)*a3)) >> 4);
        result = *(_BYTE *)(a2[2] + (a2[6] & v21 | (v21 >> 12)));
        *a3++ = result;
        --v10;
      }
      while ( v10 != 0 );
    }
    while ( v11 != 0 );
LABEL_21:
    a3 += dword_70030;
    --word_70022;
  }
  while ( word_70022 != 0 );
  return result;
}
