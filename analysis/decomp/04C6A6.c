// FixedPoint_Format  @0x4C6A6-0x4C789
// Hex-Rays decompilation, verbatim.
char __cdecl FixedPoint_Format(_BYTE *a1, int a2, int a3)
{
  _BYTE *v3; // ebx
  _BYTE *v4; // eax
  _BYTE *v5; // ecx
  _BYTE *v6; // ebx
  int v8; // [esp+0h] [ebp-10h]

  v3 = a1;
  v8 = a2;
  if ( a2 < 0 )
  {
    *a1 = 45;
    v3 = a1 + 1;
    v8 = -a2;
  }
  if ( *(_DWORD *)(a3 + 8) == -1 )
    *(_DWORD *)(a3 + 8) = 4;
  LOBYTE(v4) = itoa(a1: HIWORD(v8), a2: v3, a3: 10);
  v5 = v3;
  while ( *v3 != 0 )
    ++v3;
  if ( *(_DWORD *)(a3 + 8) != 0 )
  {
    *v3 = 46;
    v4 = nullptr;
    ++v3;
    while ( (int)v4 < *(_DWORD *)(a3 + 8) )
    {
      v8 = 10 * (unsigned __int16)v8;
      ++v4;
      *v3++ = BYTE2(v8) + 48;
    }
    *v3 = 0;
  }
  if ( (v8 & 0x8000) != 0 )
  {
    while ( v3 != v5 )
    {
      if ( *--v3 == 46 )
        --v3;
      LOBYTE(v4) = *v3;
      if ( *v3 != 57 )
      {
        *v3 = (_BYTE)v4 + 1;
        return (char)v4;
      }
      *v3 = 48;
    }
    v6 = v5 + 1;
    *v5 = 49;
    while ( 1 )
    {
      v4 = v6 + 1;
      if ( *v6 != 48 )
        break;
      ++v6;
    }
    if ( *v6 == 46 )
    {
      *v6 = 48;
      v6 += 2;
      *v4 = 46;
      while ( *v6 == 48 )
        ++v6;
    }
    *v6 = 48;
    v6[1] = 0;
  }
  return (char)v4;
}
