// sub_56E84  @0x56E84-0x572C1
// Hex-Rays decompilation, verbatim.
char __usercall sub_56E84@<al>(__int16 a1@<cx>, int a2@<ebp>, char *a3@<edi>, char *a4@<esi>)
{
  __int16 *v4; // ebp
  __int16 v5; // dx
  __int16 v6; // ax
  __int16 v7; // bx
  unsigned __int16 v8; // bp
  char result; // al
  char v10; // cl
  _BOOL1 v11; // cf
  __int16 v12; // dx
  __int16 v13; // dx
  char v14; // ah
  __int16 v15; // dx
  __int16 v16; // dx
  unsigned __int8 v17; // cl
  __int16 v18; // dx
  __int16 v19; // dx
  __int16 v20; // dx
  __int16 v21; // dx
  unsigned __int16 i; // dx
  __int16 v23; // dx
  __int16 v24; // dx
  char *v25; // [esp-8h] [ebp-8h]
  char *v26; // [esp-4h] [ebp-4h]

  v4 = *(__int16 **)(a2 + 28);
  word_70028 = *v4;
  word_7002A = v4[2];
  v5 = v4[4];
  v6 = v4[6];
  word_70048 = 0;
  word_7004A = 0;
  if ( v5 > 0 )
  {
    if ( v6 > 0 )
    {
      dword_70034 = 1;
      dword_70040 = (unsigned __int16)word_7002E;
      dword_70038 = -(unsigned __int16)word_7002E;
      dword_7003C = 1;
    }
    else
    {
      v6 = -v6;
      dword_70034 = 1;
      dword_70038 = (unsigned __int16)word_7002E;
      dword_7003C = -1;
      dword_70040 = (unsigned __int16)word_7002E;
    }
  }
  else
  {
    v5 = -v5;
    if ( v6 > 0 )
    {
      dword_70034 = -1;
      dword_70038 = -(unsigned __int16)word_7002E;
      dword_70040 = -(unsigned __int16)word_7002E;
      dword_7003C = 1;
    }
    else
    {
      v6 = -v6;
      dword_70034 = -1;
      dword_70038 = (unsigned __int16)word_7002E;
      dword_7003C = -1;
      dword_70040 = -(unsigned __int16)word_7002E;
    }
  }
  word_7004C = v5;
  word_7004E = v6;
  word_7002C = word_7002A;
  word_70026 = word_7002A;
  do
  {
    v7 = word_70028;
    v8 = word_70028;
    word_70044 = 0;
    word_70046 = 0;
    v26 = a4;
    v25 = a3;
LABEL_10:
    result = *a4++;
    v10 = 2 * result;
    if ( result < 0 )
    {
      v11 = __CFSHL__(v10, 1);
      v17 = 4 * result;
      if ( v11 )
      {
        LOBYTE(a1) = (v17 >> 2) + 1;
        do
        {
          while ( v8 < (unsigned __int16)word_70024 )
          {
            v8 += word_70028;
            LOBYTE(a1) = a1 - 1;
            if ( (_BYTE)a1 == 0 )
              goto LABEL_10;
          }
          v8 -= word_70024;
          v20 = word_7004C + word_70044;
          if ( (unsigned __int16)(word_7004C + word_70044) >= 0x1000u )
          {
            v20 -= 4096;
            a3 += dword_70034;
          }
          word_70044 = v20;
          v21 = word_7004E + word_70046;
          if ( (unsigned __int16)(word_7004E + word_70046) >= 0x1000u )
          {
            v21 -= 4096;
            a3 += dword_70038;
          }
          word_70046 = v21;
          --v7;
        }
        while ( v7 != 0 );
      }
      else
      {
        LOBYTE(a1) = (v17 >> 2) + 1;
        do
        {
          while ( v8 < (unsigned __int16)word_70024 )
          {
            v8 += word_70028;
            ++a4;
            LOBYTE(a1) = a1 - 1;
            if ( (_BYTE)a1 == 0 )
              goto LABEL_10;
          }
          v8 -= word_70024;
          result = *a4;
          *a3 = *a4;
          v18 = word_7004C + word_70044;
          if ( (unsigned __int16)(word_7004C + word_70044) >= 0x1000u )
          {
            v18 -= 4096;
            a3 += dword_70034;
          }
          word_70044 = v18;
          v19 = word_7004E + word_70046;
          if ( (unsigned __int16)(word_7004E + word_70046) >= 0x1000u )
          {
            v19 -= 4096;
            *a3 = result;
            a3 += dword_70038;
          }
          word_70046 = v19;
          --v7;
        }
        while ( v7 != 0 );
      }
    }
    else
    {
      v11 = __CFSHL__(v10, 1);
      LOBYTE(a1) = 4 * result;
      if ( v11 )
      {
        LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
        a1 *= 2;
        result = *a4++;
        v14 = 0;
        do
        {
          while ( v8 < (unsigned __int16)word_70024 )
          {
            v8 += word_70028;
            v14 ^= 1u;
            LOBYTE(a1) = a1 - 1;
            if ( (_BYTE)a1 == 0 )
              goto LABEL_10;
          }
          v8 -= word_70024;
          if ( v14 != 0 )
            *a3 = result;
          v15 = word_7004C + word_70044;
          if ( (unsigned __int16)(word_7004C + word_70044) >= 0x1000u )
          {
            v15 -= 4096;
            a3 += dword_70034;
          }
          word_70044 = v15;
          v16 = word_7004E + word_70046;
          if ( (unsigned __int16)(word_7004E + word_70046) >= 0x1000u )
          {
            v16 -= 4096;
            if ( v14 != 0 )
              *a3 = result;
            a3 += dword_70038;
          }
          word_70046 = v16;
          --v7;
        }
        while ( v7 != 0 );
      }
      else
      {
        LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
        result = *a4++;
        do
        {
          while ( v8 < (unsigned __int16)word_70024 )
          {
            v8 += word_70028;
            LOBYTE(a1) = a1 - 1;
            if ( (_BYTE)a1 == 0 )
              goto LABEL_10;
          }
          v8 -= word_70024;
          *a3 = result;
          v12 = word_7004C + word_70044;
          if ( (unsigned __int16)(word_7004C + word_70044) >= 0x1000u )
          {
            v12 -= 4096;
            a3 += dword_70034;
          }
          word_70044 = v12;
          v13 = word_7004E + word_70046;
          if ( (unsigned __int16)(word_7004E + word_70046) >= 0x1000u )
          {
            v13 -= 4096;
            *a3 = result;
            a3 += dword_70038;
          }
          word_70046 = v13;
          --v7;
        }
        while ( v7 != 0 );
      }
    }
    a3 = v25;
    a4 = v26;
    for ( i = word_70026; i <= (unsigned __int16)word_70022; i += word_7002A )
      result = sub_56B39(a1, a2: v26);
    word_70026 = i - word_70022;
    v23 = word_7004E + word_70048;
    if ( (unsigned __int16)(word_7004E + word_70048) >= 0x1000u )
    {
      v23 -= 4096;
      a3 = &v25[dword_7003C];
    }
    word_70048 = v23;
    v24 = word_7004C + word_7004A;
    if ( (unsigned __int16)(word_7004C + word_7004A) >= 0x1000u )
    {
      v24 -= 4096;
      a3 += dword_70040;
    }
    word_7004A = v24;
    --word_7002C;
  }
  while ( word_7002C != 0 );
  return result;
}
