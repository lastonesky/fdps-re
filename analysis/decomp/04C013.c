// fputc  @0x4C013-0x4C0E1
// Hex-Rays decompilation, verbatim.
int __cdecl fputc(int a1, int a2)
{
  int v3; // esi
  _BYTE *v4; // eax
  int v5; // ebp
  int v6; // edx
  _BYTE *v7; // eax
  int v8; // edi
  int v9; // edi
  int v10; // ebp

  if ( (*(_BYTE *)(a2 + 12) & 2) != 0 )
  {
    if ( *(_DWORD *)(a2 + 8) == 0 )
      _ioalloc(a1: a2);
    v3 = 1024;
    if ( a1 == 10 )
    {
      v3 = 1536;
      if ( (*(_BYTE *)(a2 + 12) & 0x40) == 0 )
      {
        v4 = *(_BYTE **)a2;
        *(_BYTE *)(a2 + 13) |= 0x10u;
        *v4 = 13;
        v5 = *(_DWORD *)(a2 + 4);
        ++*(_DWORD *)a2;
        ++v5;
        v6 = *(_DWORD *)(a2 + 20);
        *(_DWORD *)(a2 + 4) = v5;
        if ( v5 == v6 && _flush(a1: a2) != 0 )
          return -1;
      }
    }
    v7 = *(_BYTE **)a2;
    *(_BYTE *)(a2 + 13) |= 0x10u;
    *v7 = a1;
    v8 = *(_DWORD *)(a2 + 4);
    ++*(_DWORD *)a2;
    v9 = v8 + 1;
    v10 = *(_DWORD *)(a2 + 12);
    *(_DWORD *)(a2 + 4) = v9;
    if ( (v10 & v3) == 0 && v9 != *(_DWORD *)(a2 + 20) )
      return (unsigned __int8)a1;
    if ( _flush(a1: a2) != 0 )
      return -1;
    else
      return (unsigned __int8)a1;
  }
  else
  {
    _set_errno(a1: 4);
    *(_BYTE *)(a2 + 12) |= 0x20u;
    return -1;
  }
}
