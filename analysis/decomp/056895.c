// sub_56895  @0x56895-0x56927
// Hex-Rays decompilation, verbatim.
char __usercall sub_56895@<al>(
        int a1@<eax>,
        int a2@<edx>,
        unsigned int a3@<ecx>,
        int a4@<ebp>,
        _BYTE *a5@<edi>,
        _BYTE *a6@<esi>)
{
  int v6; // ebp
  __int16 v7; // bx
  char v8; // cl
  _BOOL1 v9; // cf
  _BYTE *v10; // edi

  v6 = *(_DWORD *)(a4 + 28);
  do
  {
    v7 = word_70024;
    do
    {
      while ( 1 )
      {
        while ( 1 )
        {
          LOBYTE(a1) = *a6++;
          v8 = 2 * a1;
          if ( (a1 & 0x80u) != 0 )
            break;
          v9 = __CFSHL__(v8, 1);
          LOBYTE(a3) = 4 * a1;
          if ( v9 )
          {
            LOBYTE(a3) = ((unsigned __int8)a3 >> 2) + 1;
            v7 = v7 - a3 - a3;
            LOBYTE(a1) = *a6++;
            LOBYTE(a1) = *(_BYTE *)(a1 + v6);
            do
            {
              v10 = a5 + 1;
              *v10 = a1;
              a5 = v10 + 1;
              --a3;
            }
            while ( a3 != 0 );
            if ( v7 == 0 )
              goto LABEL_17;
          }
          else
          {
            LOBYTE(a3) = ((unsigned __int8)a3 >> 2) + 1;
            v7 -= a3;
            LOBYTE(a1) = *a6++;
            LOBYTE(a1) = *(_BYTE *)(a1 + v6);
            memset(a5, a1, a3);
            a5 += a3;
            a3 = 0;
            if ( v7 == 0 )
              goto LABEL_17;
          }
        }
        v9 = __CFSHL__(v8, 1);
        LOBYTE(a3) = 4 * a1;
        if ( !v9 )
          break;
        LOBYTE(a3) = ((unsigned __int8)a3 >> 2) + 1;
        a5 += a3;
        v7 -= a3;
        if ( v7 == 0 )
          goto LABEL_17;
      }
      LOBYTE(a3) = ((unsigned __int8)a3 >> 2) + 1;
      v7 -= a3;
      do
      {
        LOBYTE(a1) = *a6++;
        LOBYTE(a1) = *(_BYTE *)(a1 + v6);
        *a5++ = a1;
        --a3;
      }
      while ( a3 != 0 );
    }
    while ( v7 != 0 );
LABEL_17:
    a5 += a2;
    --word_70022;
  }
  while ( word_70022 != 0 );
  return a1;
}
