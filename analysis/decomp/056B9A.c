// sub_56B9A  @0x56B9A-0x56E84
// Hex-Rays decompilation, verbatim.
char __usercall sub_56B9A@<al>(int a1@<ecx>, int a2@<ebp>, char *a3@<edi>, char *a4@<esi>)
{
  __int16 v4; // dx
  __int16 v5; // ax
  __int16 v6; // bx
  unsigned __int16 v7; // dx
  unsigned __int16 v8; // bp
  char result; // al
  char v10; // cl
  _BOOL1 v11; // cf
  char v12; // ah
  __int16 v13; // dx
  __int16 v14; // dx
  char *v15; // [esp-4h] [ebp-4h]

  word_70048 = 0;
  word_7004A = 0;
  v4 = *(_WORD *)(a2 + 28);
  v5 = *(_WORD *)(a2 + 30);
  if ( v4 > 0 )
  {
    if ( v5 > 0 )
    {
      dword_70034 = 1;
      dword_70040 = (unsigned __int16)word_7002E;
      dword_70038 = -(unsigned __int16)word_7002E;
      dword_7003C = 1;
    }
    else
    {
      v5 = -v5;
      dword_70034 = 1;
      dword_70038 = (unsigned __int16)word_7002E;
      dword_7003C = -1;
      dword_70040 = (unsigned __int16)word_7002E;
    }
  }
  else
  {
    v4 = -v4;
    if ( v5 > 0 )
    {
      dword_70034 = -1;
      dword_70038 = -(unsigned __int16)word_7002E;
      dword_70040 = -(unsigned __int16)word_7002E;
      dword_7003C = 1;
    }
    else
    {
      v5 = -v5;
      dword_70034 = -1;
      dword_70038 = (unsigned __int16)word_7002E;
      dword_7003C = -1;
      dword_70040 = -(unsigned __int16)word_7002E;
    }
  }
  word_7004C = v4;
  word_7004E = v5;
  do
  {
    v6 = word_70024;
    v7 = 0;
    v8 = 0;
    v15 = a3;
    do
    {
      while ( 1 )
      {
        while ( 1 )
        {
          result = *a4++;
          v10 = 2 * result;
          if ( result < 0 )
            break;
          v11 = __CFSHL__(v10, 1);
          LOBYTE(a1) = 4 * result;
          if ( v11 )
          {
            LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
            LOWORD(a1) = 2 * a1;
            v6 -= a1;
            result = *a4++;
            v12 = 0;
            do
            {
              if ( v12 != 0 )
                *a3 = result;
              v7 += word_7004C;
              if ( v7 >= 0x1000u )
              {
                v7 -= 4096;
                a3 += dword_70034;
              }
              v8 += word_7004E;
              if ( v8 >= 0x1000u )
              {
                v8 -= 4096;
                if ( v12 != 0 )
                  *a3 = result;
                a3 += dword_70038;
              }
              v12 ^= 1u;
              --a1;
            }
            while ( a1 != 0 );
            if ( v6 == 0 )
              goto LABEL_48;
          }
          else
          {
            LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
            v6 -= a1;
            result = *a4++;
            do
            {
              *a3 = result;
              v7 += word_7004C;
              if ( v7 >= 0x1000u )
              {
                v7 -= 4096;
                a3 += dword_70034;
              }
              v8 += word_7004E;
              if ( v8 >= 0x1000u )
              {
                v8 -= 4096;
                *a3 = result;
                a3 += dword_70038;
              }
              --a1;
            }
            while ( a1 != 0 );
            if ( v6 == 0 )
              goto LABEL_48;
          }
        }
        v11 = __CFSHL__(v10, 1);
        LOBYTE(a1) = 4 * result;
        if ( v11 )
          break;
        LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
        v6 -= a1;
        do
        {
          result = *a4++;
          *a3 = result;
          v7 += word_7004C;
          if ( v7 >= 0x1000u )
          {
            v7 -= 4096;
            a3 += dword_70034;
          }
          v8 += word_7004E;
          if ( v8 >= 0x1000u )
          {
            v8 -= 4096;
            *a3 = result;
            a3 += dword_70038;
          }
          --a1;
        }
        while ( a1 != 0 );
        if ( v6 == 0 )
          goto LABEL_48;
      }
      LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
      v6 -= a1;
      do
      {
        v7 += word_7004C;
        if ( v7 >= 0x1000u )
        {
          v7 -= 4096;
          a3 += dword_70034;
        }
        v8 += word_7004E;
        if ( v8 >= 0x1000u )
        {
          v8 -= 4096;
          a3 += dword_70038;
        }
        --a1;
      }
      while ( a1 != 0 );
    }
    while ( v6 != 0 );
LABEL_48:
    a3 = v15;
    v13 = word_7004E + word_70048;
    if ( (unsigned __int16)(word_7004E + word_70048) >= 0x1000u )
    {
      v13 -= 4096;
      a3 = &v15[dword_7003C];
    }
    word_70048 = v13;
    v14 = word_7004C + word_7004A;
    if ( (unsigned __int16)(word_7004C + word_7004A) >= 0x1000u )
    {
      v14 -= 4096;
      a3 += dword_70040;
    }
    word_7004A = v14;
    --word_70022;
  }
  while ( word_70022 != 0 );
  return result;
}
