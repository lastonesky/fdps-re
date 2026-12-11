// sub_56927  @0x56927-0x569CE
// Hex-Rays decompilation, verbatim.
char __usercall sub_56927@<al>(int a1@<edx>, unsigned int a2@<ecx>, _BYTE *a3@<ebp>, char *a4@<edi>, char *a5@<esi>)
{
  char v5; // dh
  char v6; // dl
  char v7; // ah
  __int16 v8; // bx
  char result; // al
  char v10; // cl
  _BOOL1 v11; // cf
  char v12; // al
  char v13; // al
  char *v14; // edi
  char v15; // al

  v5 = a3[28];
  v6 = a3[29];
  v7 = a3[30];
  do
  {
    v8 = word_70024;
    do
    {
      while ( 1 )
      {
        while ( 1 )
        {
          result = *a5++;
          v10 = 2 * result;
          if ( result < 0 )
            break;
          v11 = __CFSHL__(v10, 1);
          LOBYTE(a2) = 4 * result;
          if ( v11 )
          {
            LOBYTE(a2) = ((unsigned __int8)a2 >> 2) + 1;
            v8 = v8 - a2 - a2;
            v13 = *a5++;
            result = v6 + (v7 & (v5 + v13));
            do
            {
              v14 = a4 + 1;
              *v14 = result;
              a4 = v14 + 1;
              --a2;
            }
            while ( a2 != 0 );
            if ( v8 == 0 )
              goto LABEL_17;
          }
          else
          {
            LOBYTE(a2) = ((unsigned __int8)a2 >> 2) + 1;
            v8 -= a2;
            v12 = *a5++;
            result = v6 + (v7 & (v5 + v12));
            memset(a4, result, a2);
            a4 += a2;
            a2 = 0;
            if ( v8 == 0 )
              goto LABEL_17;
          }
        }
        v11 = __CFSHL__(v10, 1);
        LOBYTE(a2) = 4 * result;
        if ( !v11 )
          break;
        LOBYTE(a2) = ((unsigned __int8)a2 >> 2) + 1;
        a4 += a2;
        v8 -= a2;
        if ( v8 == 0 )
          goto LABEL_17;
      }
      LOBYTE(a2) = ((unsigned __int8)a2 >> 2) + 1;
      v8 -= a2;
      do
      {
        v15 = *a5++;
        result = v6 + (v7 & (v5 + v15));
        *a4++ = result;
        --a2;
      }
      while ( a2 != 0 );
    }
    while ( v8 != 0 );
LABEL_17:
    a4 += a1;
    --word_70022;
  }
  while ( word_70022 != 0 );
  return result;
}
