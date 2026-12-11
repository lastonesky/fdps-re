// __fill_buffer  @0x4BE17-0x4BED2
// Hex-Rays decompilation, verbatim.
int __cdecl _fill_buffer(int a1)
{
  char v1; // ah
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // ebp
  char v6; // ch

  if ( *(_DWORD *)(a1 + 8) == 0 )
    _ioalloc(a1);
  v1 = *(_BYTE *)(a1 + 13);
  if ( (v1 & 0x20) != 0 && (v1 & 6) != 0 )
    _flushall(a1: 0x2000);
  *(_DWORD *)a1 = *(_DWORD *)(a1 + 8);
  v2 = *(_DWORD *)(a1 + 12) & 0x2400;
  *(_BYTE *)(a1 + 12) &= ~4u;
  if ( v2 != 9216 || *(_DWORD *)(a1 + 16) != 0 )
  {
    if ( (*(_BYTE *)(a1 + 13) & 4) != 0 )
      v4 = 1;
    else
      v4 = *(_DWORD *)(a1 + 20);
    *(_DWORD *)(a1 + 4) = _qread(_EAX: v4);
  }
  else
  {
    *(_DWORD *)(a1 + 4) = 0;
    v3 = getche();
    if ( v3 != -1 )
    {
      **(_BYTE **)a1 = v3;
      *(_DWORD *)(a1 + 4) = 1;
    }
  }
  v5 = *(_DWORD *)(a1 + 4);
  if ( v5 <= 0 )
  {
    if ( v5 != 0 )
    {
      v6 = *(_BYTE *)(a1 + 12);
      *(_DWORD *)(a1 + 4) = 0;
      *(_BYTE *)(a1 + 12) = v6 | 0x20;
    }
    else
    {
      *(_BYTE *)(a1 + 12) |= 0x10u;
    }
  }
  return *(_DWORD *)(a1 + 4);
}
