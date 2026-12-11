// fseek  @0x42BF6-0x42D49
// Hex-Rays decompilation, verbatim.
int __cdecl fseek(int a1, int a2, unsigned int a3)
{
  int v3; // esi
  char v4; // ah
  int result; // eax
  int v6; // eax
  int v7; // ebp
  int v8; // eax
  int v9; // [esp-Ch] [ebp-1Ch]
  int v10; // [esp-Ch] [ebp-1Ch]

  v3 = a2;
  v4 = *(_BYTE *)(a1 + 12);
  if ( (v4 & 6) != 0 )
  {
    if ( (*(_BYTE *)(a1 + 13) & 0x10) != 0 )
    {
      if ( _flush(a1) != 0 )
      {
        if ( a3 == 0 && a2 < 0 )
          _set_errno(a1: 9);
        return -1;
      }
    }
    else
    {
      if ( a3 == 1 )
        v3 = a2 - *(_DWORD *)(a1 + 4);
      v6 = *(_DWORD *)(a1 + 8);
      *(_DWORD *)(a1 + 4) = 0;
      *(_DWORD *)a1 = v6;
    }
    v9 = *(_DWORD *)(a1 + 16);
    *(_BYTE *)(a1 + 12) &= 0xEBu;
    result = lseek(a1: v9, a2: v3, a3);
    if ( result == -1 )
      return result;
    return 0;
  }
  if ( a3 == 0 )
  {
    v8 = tell(a1: *(_DWORD *)(a1 + 16));
    if ( _update_buffer(a1: a2 - (v8 - *(_DWORD *)(a1 + 4)), a2: a1) != 0 )
    {
      result = lseek(a1: *(_DWORD *)(a1 + 16), a2, a3: 0);
      if ( result == -1 )
        return result;
    }
    return 0;
  }
  if ( a3 <= 1 )
  {
    v7 = *(_DWORD *)(a1 + 4);
    if ( _update_buffer(a1: a2, a2: a1) != 0 )
    {
      result = lseek(a1: *(_DWORD *)(a1 + 16), a2: a2 - v7, a3);
      if ( result == -1 )
        return result;
    }
    return 0;
  }
  if ( a3 != 2 )
  {
    _set_errno(a1: 9);
    return -1;
  }
  *(_DWORD *)(a1 + 4) = 0;
  *(_BYTE *)(a1 + 12) = v4 & 0xEF;
  v10 = *(_DWORD *)(a1 + 16);
  *(_DWORD *)a1 = *(_DWORD *)(a1 + 8);
  result = lseek(a1: v10, a2, a3: 2);
  if ( result != -1 )
    return 0;
  return result;
}
