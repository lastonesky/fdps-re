// getprintspecs  @0x4C44A-0x4C58A
// Hex-Rays decompilation, verbatim.
unsigned __int8 *__cdecl getprintspecs(int a1, int *a2, int a3)
{
  unsigned __int8 *result; // eax
  int v4; // ecx
  int v5; // edx
  int v6; // edx
  int v7; // edi
  char v8; // dh
  int v9; // edx
  int v10; // edx
  int v11; // edx
  unsigned __int8 v12; // cl

  *(_BYTE *)(a3 + 23) = 0;
  *(_BYTE *)(a3 + 22) = 32;
  result = (unsigned __int8 *)evalflags(a1, a2: a3);
  *(_DWORD *)(a3 + 4) = 0;
  if ( *result < 0x30u || *result > 0x39u )
  {
    if ( *result == 42 )
    {
      v5 = *a2 + 4;
      *a2 = v5;
      v6 = *(_DWORD *)(v5 - 4);
      *(_DWORD *)(a3 + 4) = v6;
      if ( v6 < 0 )
      {
        v7 = -v6;
        v8 = *(_BYTE *)(a3 + 20) | 8;
        *(_DWORD *)(a3 + 4) = v7;
        *(_BYTE *)(a3 + 20) = v8;
      }
      ++result;
    }
  }
  else
  {
    do
    {
      v4 = *result++ - 48 + 10 * *(_DWORD *)(a3 + 4);
      *(_DWORD *)(a3 + 4) = v4;
    }
    while ( *result >= 0x30u && *result <= 0x39u );
  }
  *(_DWORD *)(a3 + 8) = -1;
  if ( *result == 46 )
  {
    ++result;
    *(_DWORD *)(a3 + 8) = 0;
    if ( *result == 42 )
    {
      v9 = *a2 + 4;
      *a2 = v9;
      v10 = *(_DWORD *)(v9 - 4);
      *(_DWORD *)(a3 + 8) = v10;
      if ( v10 < 0 )
        *(_DWORD *)(a3 + 8) = -1;
      ++result;
    }
    else
    {
      while ( *result >= 0x30u && *result <= 0x39u )
      {
        v11 = *result++ - 48;
        *(_DWORD *)(a3 + 8) = v11 + 10 * *(_DWORD *)(a3 + 8);
      }
    }
  }
  v12 = *result;
  if ( *result < 0x4Eu )
  {
    if ( v12 < 0x46u )
      return result;
    if ( v12 <= 0x46u )
    {
      *(_BYTE *)(a3 + 20) |= 0x80u;
    }
    else
    {
      if ( v12 != 76 )
        return result;
      *(_BYTE *)(a3 + 20) |= 0x40u;
    }
    return ++result;
  }
  if ( *result <= 0x4Eu )
  {
    *(_BYTE *)(a3 + 20) |= 0x40u;
    ++result;
  }
  else if ( v12 < 0x6Cu )
  {
    if ( v12 == 104 )
    {
      *(_BYTE *)(a3 + 20) |= 0x10u;
      ++result;
    }
  }
  else if ( v12 <= 0x6Cu || v12 == 119 )
  {
    *(_BYTE *)(a3 + 20) |= 0x20u;
    ++result;
  }
  return result;
}
