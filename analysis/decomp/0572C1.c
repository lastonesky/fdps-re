// sub_572C1  @0x572C1-0x5735D
// Hex-Rays decompilation, verbatim.
char __usercall sub_572C1@<al>(int a1@<ecx>, char *a2@<edi>, char *a3@<esi>)
{
  int v3; // ebx
  int v4; // edx
  char *v5; // edi
  char result; // al
  char v7; // cl
  _BOOL1 v8; // cf
  char *v9; // edi

  HIWORD(v3) = 0;
  v4 = (unsigned __int16)word_7002E;
  do
  {
    LOWORD(v3) = word_70024;
    v5 = &a2[v3 - 1];
    do
    {
      while ( 1 )
      {
        while ( 1 )
        {
          result = *a3++;
          v7 = 2 * result;
          if ( result < 0 )
            break;
          v8 = __CFSHL__(v7, 1);
          LOBYTE(a1) = 4 * result;
          if ( v8 )
          {
            LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
            LOWORD(v3) = v3 - a1 - a1;
            result = *a3++;
            do
            {
              v9 = v5 - 1;
              *v9 = result;
              v5 = v9 - 1;
              --a1;
            }
            while ( a1 != 0 );
            if ( (_WORD)v3 == 0 )
              goto LABEL_20;
          }
          else
          {
            LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
            LOWORD(v3) = v3 - a1;
            result = *a3++;
            while ( a1 != 0 )
            {
              *v5-- = result;
              --a1;
            }
            if ( (_WORD)v3 == 0 )
              goto LABEL_20;
          }
        }
        v8 = __CFSHL__(v7, 1);
        LOBYTE(a1) = 4 * result;
        if ( !v8 )
          break;
        LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
        v5 -= a1;
        LOWORD(v3) = v3 - a1;
        if ( (_WORD)v3 == 0 )
          goto LABEL_20;
      }
      LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
      LOWORD(v3) = v3 - a1;
      do
      {
        result = *a3++;
        *v5-- = result;
        --a1;
      }
      while ( a1 != 0 );
    }
    while ( (_WORD)v3 != 0 );
LABEL_20:
    a2 = &v5[v4];
    --word_70022;
  }
  while ( word_70022 != 0 );
  return result;
}
