// sub_4B108  @0x4B108-0x4B2BD
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_4B108(int a1, char a2, unsigned int a3, unsigned __int8 a4)
{
  unsigned int v4; // esi
  int v5; // ecx
  _DWORD *result; // eax

  v4 = a2 & 0xF0;
  v5 = a2 & 0xF;
  result = (_DWORD *)(a1 + 4 * v5);
  if ( v4 < 0xC0 )
  {
    if ( v4 == 176 )
    {
      if ( a3 < 0x5B )
      {
        if ( a3 < 7 )
        {
          if ( a3 != 0 )
          {
            if ( a3 <= 1 )
            {
              *(_DWORD *)(a1 + 4 * v5 + 576) = a4;
              return (_DWORD *)a4;
            }
            else if ( a3 == 6 )
            {
              *(_DWORD *)(a1 + 4 * v5 + 1024) = a4;
              return (_DWORD *)a4;
            }
          }
        }
        else if ( a3 <= 7 )
        {
          *(_DWORD *)(a1 + 4 * v5 + 640) = a4;
          return (_DWORD *)a4;
        }
        else if ( a3 < 0xB )
        {
          if ( a3 == 10 )
          {
            *(_DWORD *)(a1 + 4 * v5 + 704) = a4;
            return (_DWORD *)a4;
          }
        }
        else if ( a3 <= 0xB )
        {
          *(_DWORD *)(a1 + 4 * v5 + 768) = a4;
          return (_DWORD *)a4;
        }
        else if ( a3 == 64 )
        {
          result[208] = a4;
        }
      }
      else if ( a3 <= 0x5B )
      {
        result[224] = a4;
      }
      else if ( a3 < 0x70 )
      {
        if ( a3 < 0x6E )
        {
          if ( a3 == 93 )
            result[240] = a4;
        }
        else if ( a3 <= 0x6E )
        {
          result[48] = a4;
        }
        else
        {
          result[64] = a4;
        }
      }
      else if ( a3 <= 0x70 )
      {
        result[80] = a4;
      }
      else if ( a3 < 0x73 )
      {
        if ( a3 == 114 )
          result[96] = a4;
      }
      else if ( a3 <= 0x73 )
      {
        result[112] = a4;
      }
      else if ( a3 == 119 )
      {
        result[128] = a4;
      }
    }
  }
  else if ( v4 <= 0xC0 )
  {
    *result = (unsigned __int8)a3;
  }
  else if ( v4 == 224 )
  {
    result[16] = (unsigned __int8)a3;
    result[32] = a4;
  }
  return result;
}
