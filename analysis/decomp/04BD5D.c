// fgetc  @0x4BD5D-0x4BDE8
// Hex-Rays decompilation, verbatim.
int __cdecl fgetc(int a1)
{
  int result; // eax
  int v2; // edx
  int v3; // esi

  if ( (*(_BYTE *)(a1 + 12) & 1) != 0 )
  {
    v2 = *(_DWORD *)(a1 + 4) - 1;
    *(_DWORD *)(a1 + 4) = v2;
    if ( v2 >= 0 )
      result = *(unsigned __int8 *)(*(_DWORD *)a1)++;
    else
      result = _filbuf(a1);
  }
  else
  {
    _set_errno(a1: 4);
    result = -1;
    *(_BYTE *)(a1 + 12) |= 0x20u;
  }
  if ( (*(_BYTE *)(a1 + 12) & 0x40) == 0 )
  {
    if ( result == 13 )
    {
      v3 = *(_DWORD *)(a1 + 4) - 1;
      *(_DWORD *)(a1 + 4) = v3;
      if ( v3 >= 0 )
        result = *(unsigned __int8 *)(*(_DWORD *)a1)++;
      else
        result = _filbuf(a1);
    }
    if ( result == 26 )
    {
      *(_BYTE *)(a1 + 12) |= 0x10u;
      return -1;
    }
  }
  return result;
}
