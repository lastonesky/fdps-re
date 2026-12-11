// sub_569CE  @0x569CE-0x56B39
// Hex-Rays decompilation, verbatim.
char __usercall sub_569CE@<al>(int a1@<ebp>, char *a2@<edi>, char *a3@<esi>)
{
  unsigned __int16 v3; // dx
  __int16 v4; // bx
  unsigned __int16 v5; // bp
  char result; // al
  char v7; // cl
  _BOOL1 v8; // cf
  unsigned __int8 v9; // cl
  char v10; // cl
  char v11; // cl
  char v12; // ah
  unsigned __int8 v13; // cl
  char v14; // cl
  char v15; // cl
  unsigned __int16 i; // bp

  word_70028 = *(_WORD *)(a1 + 28);
  word_7002A = *(_WORD *)(a1 + 30);
  word_7002C = word_7002A;
  word_70026 = word_7002A;
  dword_70030 = (unsigned __int16)(word_7002E - word_70028);
  v3 = word_70024;
  do
  {
    v4 = word_70028;
    v5 = word_70028;
LABEL_3:
    result = *a3++;
    v7 = 2 * result;
    if ( result < 0 )
    {
      v8 = __CFSHL__(v7, 1);
      v13 = 4 * result;
      if ( v8 )
      {
        v15 = (v13 >> 2) + 1;
        do
        {
          while ( v5 < v3 )
          {
            v5 += word_70028;
            if ( --v15 == 0 )
              goto LABEL_3;
          }
          v5 -= v3;
          ++a2;
          --v4;
        }
        while ( v4 != 0 );
      }
      else
      {
        v14 = (v13 >> 2) + 1;
        do
        {
          while ( v5 < v3 )
          {
            v5 += word_70028;
            ++a3;
            if ( --v14 == 0 )
              goto LABEL_3;
          }
          v5 -= v3;
          result = *a3;
          *a2++ = *a3;
          --v4;
        }
        while ( v4 != 0 );
      }
    }
    else
    {
      v8 = __CFSHL__(v7, 1);
      v9 = 4 * result;
      if ( v8 )
      {
        v11 = 2 * ((v9 >> 2) + 1);
        result = *a3++;
        v12 = 0;
        do
        {
          while ( v5 < v3 )
          {
            v5 += word_70028;
            v12 ^= 1u;
            if ( --v11 == 0 )
              goto LABEL_3;
          }
          v5 -= v3;
          if ( v12 != 0 )
            *a2 = result;
          ++a2;
          --v4;
        }
        while ( v4 != 0 );
      }
      else
      {
        v10 = (v9 >> 2) + 1;
        result = *a3++;
        do
        {
          while ( v5 < v3 )
          {
            v5 += word_70028;
            if ( --v10 == 0 )
              goto LABEL_3;
          }
          v5 -= v3;
          *a2++ = result;
          --v4;
        }
        while ( v4 != 0 );
      }
    }
    for ( i = word_70026; i <= (unsigned __int16)word_70022; i += word_7002A )
      result = sub_56B39();
    word_70026 = i - word_70022;
    a2 += dword_70030;
    --word_7002C;
  }
  while ( word_7002C != 0 );
  return result;
}
