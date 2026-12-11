// sub_57686  @0x57686-0x577E4
// Hex-Rays decompilation, verbatim.
char __usercall sub_57686@<al>(int a1@<edx>, _DWORD *a2@<ebp>, char *a3@<edi>, char *a4@<esi>)
{
  int *v4; // eax
  int v5; // ebx
  unsigned int v6; // ecx
  int v7; // edx
  int v8; // eax
  int v9; // ecx
  unsigned int v10; // ecx
  __int16 v11; // bx
  char result; // al
  char v13; // cl
  _BOOL1 v14; // cf
  int v15; // eax
  unsigned int v16; // eax
  int v17; // eax
  unsigned int v18; // eax
  char *v19; // edi
  int v20; // eax
  unsigned int v21; // eax

  dword_70030 = a1;
  v4 = (int *)a2[7];
  a2[7] = v4[3];
  a2[2] = v4[2];
  v5 = *v4;
  v6 = v4[1];
  v7 = 9216;
  v8 = 0;
  if ( v6 > 8 )
  {
    v6 = 16 - v6;
    v8 = 9216;
    v7 = 0;
  }
  v9 = v5 + (v6 << 10);
  a2[3] = v9 + v8;
  a2[4] = v9 + v7;
  a2[5] = 986895;
  a2[6] = 0xFFFF;
  a2[7] = *(_DWORD *)(a2[3] + 4 * a2[7]);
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
            v18 = a2[5] & ((unsigned int)(a2[7] + *(_DWORD *)(a2[4] + 4 * v17)) >> 4);
            result = *(_BYTE *)(a2[2] + (a2[6] & v18 | (v18 >> 12)));
            do
            {
              v19 = a3 + 1;
              *v19 = result;
              a3 = v19 + 1;
              --v10;
            }
            while ( v10 != 0 );
            if ( v11 == 0 )
              goto LABEL_19;
          }
          else
          {
            LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
            v11 -= v10;
            v15 = (unsigned __int8)*a4++;
            v16 = a2[5] & ((unsigned int)(a2[7] + *(_DWORD *)(a2[4] + 4 * v15)) >> 4);
            result = *(_BYTE *)(a2[2] + (a2[6] & v16 | (v16 >> 12)));
            memset(a3, result, v10);
            a3 += v10;
            v10 = 0;
            if ( v11 == 0 )
              goto LABEL_19;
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
          goto LABEL_19;
      }
      LOBYTE(v10) = ((unsigned __int8)v10 >> 2) + 1;
      v11 -= v10;
      do
      {
        v20 = (unsigned __int8)*a4++;
        v21 = a2[5] & ((unsigned int)(a2[7] + *(_DWORD *)(a2[4] + 4 * v20)) >> 4);
        result = *(_BYTE *)(a2[2] + (a2[6] & v21 | (v21 >> 12)));
        *a3++ = result;
        --v10;
      }
      while ( v10 != 0 );
    }
    while ( v11 != 0 );
LABEL_19:
    a3 += dword_70030;
    --word_70022;
  }
  while ( word_70022 != 0 );
  return result;
}
