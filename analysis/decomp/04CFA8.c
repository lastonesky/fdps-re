// ungetc  @0x4CFA8-0x4D04A
// Hex-Rays decompilation, verbatim.
int __cdecl ungetc(int a1, int a2)
{
  int v3; // esi
  int v4; // eax
  char v5; // cl
  _BYTE *v6; // eax
  char v7; // dl
  unsigned __int8 *v8; // eax

  if ( a1 == -1 )
    return -1;
  if ( (*(_BYTE *)(a2 + 13) & 0x10) != 0 || (*(_BYTE *)(a2 + 12) & 1) == 0 )
    return -1;
  if ( *(_DWORD *)(a2 + 8) == 0 )
    _ioalloc(a1: a2);
  v3 = *(_DWORD *)(a2 + 4);
  if ( v3 != 0 )
  {
    if ( *(_DWORD *)a2 != *(_DWORD *)(a2 + 8) )
    {
      v8 = (unsigned __int8 *)(*(_DWORD *)a2 - 1);
      *(_DWORD *)(a2 + 4) = v3 + 1;
      *(_DWORD *)a2 = v8;
      if ( *v8 != a1 )
        *(_BYTE *)(a2 + 12) |= 4u;
      v6 = *(_BYTE **)a2;
      v7 = a1;
      goto LABEL_14;
    }
    return -1;
  }
  v4 = *(_DWORD *)(a2 + 20) + *(_DWORD *)(a2 + 8);
  *(_DWORD *)(a2 + 4) = 1;
  v5 = *(_BYTE *)(a2 + 12);
  *(_DWORD *)a2 = v4 - 1;
  v6 = *(_BYTE **)a2;
  v7 = a1;
  *(_BYTE *)(a2 + 12) = v5 | 4;
LABEL_14:
  *v6 = v7;
  *(_BYTE *)(a2 + 12) &= ~0x10u;
  return (unsigned __int8)a1;
}
