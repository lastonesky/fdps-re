// sub_5677D  @0x5677D-0x567FD
// Hex-Rays decompilation, verbatim.
char __usercall sub_5677D@<al>(int a1@<edx>, unsigned int a2@<ecx>, char *a3@<edi>, char *a4@<esi>)
{
  __int16 v4; // bx
  char result; // al
  char v6; // cl
  _BOOL1 v7; // cf
  char *v8; // edi

  do
  {
    v4 = word_70024;
    do
    {
      while ( 1 )
      {
        while ( 1 )
        {
          result = *a4++;
          v6 = 2 * result;
          if ( result >= 0 )
            break;
          v7 = __CFSHL__(v6, 1);
          LOBYTE(a2) = 4 * result;
          if ( v7 )
          {
            LOBYTE(a2) = ((unsigned __int8)a2 >> 2) + 1;
            a3 += a2;
            v4 -= a2;
            if ( v4 == 0 )
              goto LABEL_14;
          }
          else
          {
            LOBYTE(a2) = ((unsigned __int8)a2 >> 2) + 1;
            v4 -= a2;
            qmemcpy(a3, a4, a2);
            a4 += a2;
            a3 += a2;
            a2 = 0;
            if ( v4 == 0 )
              goto LABEL_14;
          }
        }
        v7 = __CFSHL__(v6, 1);
        LOBYTE(a2) = 4 * result;
        if ( v7 )
          break;
        LOBYTE(a2) = ((unsigned __int8)a2 >> 2) + 1;
        v4 -= a2;
        result = *a4++;
        memset(a3, result, a2);
        a3 += a2;
        a2 = 0;
        if ( v4 == 0 )
          goto LABEL_14;
      }
      LOBYTE(a2) = ((unsigned __int8)a2 >> 2) + 1;
      v4 = v4 - a2 - a2;
      result = *a4++;
      do
      {
        v8 = a3 + 1;
        *v8 = result;
        a3 = v8 + 1;
        --a2;
      }
      while ( a2 != 0 );
    }
    while ( v4 != 0 );
LABEL_14:
    a3 += a1;
    --word_70022;
  }
  while ( word_70022 != 0 );
  return result;
}
