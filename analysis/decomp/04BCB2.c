// __ioalloc  @0x4BCB2-0x4BD32
// Hex-Rays decompilation, verbatim.
int __cdecl _ioalloc(int a1)
{
  char v1; // ah
  int v2; // eax
  char v3; // cl
  int result; // eax

  _chktty(a1);
  if ( *(_DWORD *)(a1 + 20) == 0 )
  {
    v1 = *(_BYTE *)(a1 + 13);
    if ( (v1 & 2) != 0 )
    {
      *(_DWORD *)(a1 + 20) = 134;
    }
    else if ( (v1 & 4) != 0 )
    {
      *(_DWORD *)(a1 + 20) = 1;
    }
    else
    {
      *(_DWORD *)(a1 + 20) = 4096;
    }
  }
  v2 = malloc(a1: *(_DWORD *)(a1 + 20));
  *(_DWORD *)(a1 + 8) = v2;
  if ( v2 != 0 )
  {
    *(_BYTE *)(a1 + 12) |= 8u;
  }
  else
  {
    v3 = *(_BYTE *)(a1 + 13);
    *(_DWORD *)(a1 + 20) = 1;
    v3 &= 0xF8u;
    *(_DWORD *)(a1 + 8) = a1 + 24;
    *(_BYTE *)(a1 + 13) = v3;
    *(_BYTE *)(a1 + 13) = v3 | 4;
  }
  result = *(_DWORD *)(a1 + 8);
  *(_DWORD *)(a1 + 4) = 0;
  *(_DWORD *)a1 = result;
  return result;
}
