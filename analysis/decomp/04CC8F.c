// __fprtf  @0x4CC8F-0x4CD26
// Hex-Rays decompilation, verbatim.
int __cdecl _fprtf(int a1, _BYTE *a2, int *a3)
{
  int v3; // edx
  int v4; // ebp
  char v5; // dl
  int v6; // edi
  int v7; // esi
  char v8; // ch

  v3 = *(_DWORD *)(a1 + 8);
  v4 = *(_DWORD *)(a1 + 12) & 0x30;
  *(_BYTE *)(a1 + 12) &= 0xCFu;
  if ( v3 == 0 )
    _ioalloc(a1);
  v5 = *(_BYTE *)(a1 + 13);
  v6 = 0;
  if ( (v5 & 4) != 0 )
  {
    *(_BYTE *)(a1 + 13) = v5 & 0xFA;
    v6 = 1;
    *(_BYTE *)(a1 + 13) = v5 & 0xFA | 1;
  }
  v7 = _prtf(a1, a2, a3, a4: (void (__cdecl *)(int *, int))file_putc);
  if ( v6 != 0 )
  {
    v8 = *(_BYTE *)(a1 + 13) & 0xFA;
    *(_BYTE *)(a1 + 13) = v8;
    *(_BYTE *)(a1 + 13) = v8 | 4;
    _flush(a1);
  }
  if ( (*(_BYTE *)(a1 + 12) & 0x20) != 0 )
    v7 = -1;
  *(_DWORD *)(a1 + 12) |= v4;
  return v7;
}
