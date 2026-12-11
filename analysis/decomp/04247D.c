// fread  @0x4247D-0x4262E
// Hex-Rays decompilation, verbatim.
int __cdecl fread(char *a1, unsigned int a2, int a3, int *a4)
{
  unsigned int v5; // ebp
  unsigned int v6; // ecx
  unsigned int v7; // edx
  unsigned int v8; // eax
  unsigned int v9; // eax
  int v10; // eax
  char *v11; // ebp
  unsigned __int8 *v12; // eax
  int v13; // edx
  int v14; // eax
  unsigned __int8 *v15; // eax
  unsigned int v16; // [esp+0h] [ebp-14h]

  if ( (a4[3] & 1) != 0 )
  {
    if ( a2 * a3 != 0 )
    {
      if ( a4[2] == 0 )
        _ioalloc(a1: a4);
      v16 = 0;
      if ( (a4[3] & 0x40) != 0 )
      {
        v5 = a2 * a3;
        while ( 1 )
        {
          v6 = a4[1];
          if ( v6 != 0 )
          {
            v7 = a4[1];
            if ( v6 > v5 )
              v7 = v5;
            qmemcpy(a1, (const void *)*a4, v7);
            v5 -= v7;
            a1 += v7;
            v8 = a4[1] - v7;
            *a4 += v7;
            v16 += v7;
            a4[1] = v8;
          }
          if ( v5 == 0 )
            break;
          if ( v5 >= a4[5] || (*((_BYTE *)a4 + 13) & 4) != 0 )
          {
            v9 = v5;
            if ( (*((_BYTE *)a4 + 13) & 4) == 0 && v5 > 0x200 )
              LOWORD(v9) = v5 & 0xFE00;
            v10 = _qread(a1: a4[4], a2: a1, a3: v9);
            if ( v10 == -1 )
            {
              *((_BYTE *)a4 + 12) |= 0x20u;
              return v16 / a2;
            }
            if ( v10 == 0 )
              goto LABEL_22;
            v5 -= v10;
            a1 += v10;
            v16 += v10;
          }
          else if ( _fill_buffer(a1: a4) == 0 )
          {
            return v16 / a2;
          }
        }
      }
      else
      {
        v11 = a1;
        while ( a4[1] != 0 || _fill_buffer(a1: a4) != 0 )
        {
          v12 = (unsigned __int8 *)*a4;
          v13 = *a4 + 1;
          --a4[1];
          *a4 = v13;
          v14 = *v12;
          if ( v14 == 13 )
          {
            if ( a4[1] == 0 && _fill_buffer(a1: a4) == 0 )
              return v16 / a2;
            --a4[1];
            v15 = (unsigned __int8 *)(*a4)++;
            v14 = *v15;
          }
          if ( v14 == 26 )
          {
LABEL_22:
            *((_BYTE *)a4 + 12) |= 0x10u;
            return v16 / a2;
          }
          *v11++ = v14;
          ++v16;
          if ( v11 == &a1[a2 * a3] )
            return v16 / a2;
        }
      }
      return v16 / a2;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    _set_errno(a1: 4);
    *((_BYTE *)a4 + 12) |= 0x20u;
    return 0;
  }
}
