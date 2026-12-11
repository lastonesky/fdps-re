// __STOSD  @0x4C127-0x4C193
// Hex-Rays decompilation, verbatim.
_DWORD *__fastcall _STOSD(_DWORD *result, int a2, int a3, unsigned int a4)
{
  unsigned int v4; // ecx
  unsigned int v5; // ecx
  unsigned int v6; // ecx
  char v7; // [esp-4h] [ebp-4h]

  if ( a4 != 0 )
  {
    do
    {
      if ( ((unsigned __int8)result & 0x1F) == 0 )
        break;
      *result++ = a2;
      --a4;
    }
    while ( a4 != 0 );
    v7 = a4;
    v4 = a4 >> 2;
    if ( v4 != 0 )
    {
      v5 = v4 - 1;
      if ( v5 != 0 )
      {
        while ( 1 )
        {
          *result = a2;
          result[1] = a2;
          v6 = v5 - 1;
          result[2] = a2;
          result[3] = a2;
          if ( v6 == 0 )
            break;
          result[4] = a2;
          result[5] = a2;
          v5 = v6 - 1;
          result[6] = a2;
          result[7] = a2;
          result += 8;
          if ( v5 == 0 )
          {
            result -= 4;
            break;
          }
        }
        result += 4;
      }
      *result = a2;
      result[1] = a2;
      result[2] = a2;
      result[3] = a2;
      result += 4;
    }
    if ( (v7 & 3) != 0 )
    {
      *result++ = a2;
      if ( (v7 & 3) != 1 )
      {
        *result++ = a2;
        if ( (v7 & 3) != 2 )
          *result++ = a2;
      }
    }
  }
  return result;
}
