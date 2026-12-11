// sub_567FD  @0x567FD-0x56895
// Hex-Rays decompilation, verbatim.
char __usercall sub_567FD@<al>(
        int a1@<eax>,
        int a2@<edx>,
        unsigned int a3@<ecx>,
        int a4@<ebp>,
        _BYTE *a5@<edi>,
        char *a6@<esi>)
{
  int v6; // ebp
  __int16 v7; // bx
  char v8; // al
  char v9; // cl
  _BOOL1 v10; // cf
  _BYTE *v11; // edi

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
          v8 = *a6++;
          v9 = 2 * v8;
          if ( v8 < 0 )
            break;
          v10 = __CFSHL__(v9, 1);
          LOBYTE(a3) = 4 * v8;
          if ( v10 )
          {
            LOBYTE(a3) = ((unsigned __int8)a3 >> 2) + 1;
            v7 = v7 - a3 - a3;
            LOBYTE(a1) = *a6++;
            LOBYTE(a1) = *(_BYTE *)(a1 + v6);
            do
            {
              v11 = a5 + 1;
              *v11 = a1;
              a5 = v11 + 1;
              --a3;
            }
            while ( a3 != 0 );
            if ( v7 == 0 )
              goto LABEL_19;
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
              goto LABEL_19;
          }
        }
        v10 = __CFSHL__(v9, 1);
        LOBYTE(a3) = 4 * v8;
        if ( v10 )
          break;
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
        if ( v7 == 0 )
          goto LABEL_19;
      }
      LOBYTE(a3) = ((unsigned __int8)a3 >> 2) + 1;
      v7 -= a3;
      do
      {
        LOBYTE(a1) = *a5;
        LOBYTE(a1) = *(_BYTE *)(a1 + v6);
        *a5++ = a1;
        --a3;
      }
      while ( a3 != 0 );
    }
    while ( v7 != 0 );
LABEL_19:
    a5 += a2;
    --word_70022;
  }
  while ( word_70022 != 0 );
  return a1;
}
