// sub_48250  @0x48250-0x48403
// Hex-Rays decompilation, verbatim.
unsigned int __cdecl sub_48250(int a1, char a2, unsigned int a3, unsigned __int8 a4)
{
  unsigned int result; // eax
  int v5; // ecx
  unsigned int v6; // edi
  _DWORD *v7; // ebx

  result = a3;
  v5 = a2 & 0xF;
  v6 = a2 & 0xF0;
  v7 = (_DWORD *)(a1 + 4 * v5);
  if ( v6 < 0xC0 )
  {
    if ( v6 == 176 )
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
              return a4;
            }
            else if ( a3 == 6 )
            {
              *(_DWORD *)(a1 + 4 * v5 + 1024) = a4;
              return a4;
            }
          }
        }
        else if ( a3 <= 7 )
        {
          *(_DWORD *)(a1 + 4 * v5 + 640) = a4;
          return a4;
        }
        else if ( a3 < 0xB )
        {
          if ( a3 == 10 )
          {
            *(_DWORD *)(a1 + 4 * v5 + 704) = a4;
            return a4;
          }
        }
        else if ( a3 <= 0xB )
        {
          *(_DWORD *)(a1 + 4 * v5 + 768) = a4;
          return a4;
        }
        else if ( a3 == 64 )
        {
          v7[208] = a4;
          return a4;
        }
      }
      else if ( a3 <= 0x5B )
      {
        v7[224] = a4;
        return a4;
      }
      else if ( a3 < 0x70 )
      {
        if ( a3 < 0x6E )
        {
          if ( a3 == 93 )
          {
            v7[240] = a4;
            return a4;
          }
        }
        else
        {
          result = a4;
          if ( a3 <= 0x6E )
            v7[48] = a4;
          else
            v7[64] = a4;
        }
      }
      else if ( a3 <= 0x70 )
      {
        v7[80] = a4;
        return a4;
      }
      else if ( a3 < 0x73 )
      {
        if ( a3 == 114 )
        {
          v7[96] = a4;
          return a4;
        }
      }
      else if ( a3 <= 0x73 )
      {
        v7[112] = a4;
        return a4;
      }
      else if ( a3 == 119 )
      {
        v7[128] = a4;
        return a4;
      }
    }
  }
  else if ( v6 <= 0xC0 )
  {
    *v7 = (unsigned __int8)a3;
    return (unsigned __int8)a3;
  }
  else if ( v6 == 224 )
  {
    v7[16] = (unsigned __int8)a3;
    v7[32] = a4;
    return a4;
  }
  return result;
}
