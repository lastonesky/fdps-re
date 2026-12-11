// __doclose  @0x4270A-0x427B1
// Hex-Rays decompilation, verbatim.
int __cdecl _doclose(int a1, int a2)
{
  int v2; // esi
  int v3; // eax
  _BYTE v5[28]; // [esp+0h] [ebp-1Ch] BYREF

  if ( *(_DWORD *)(a1 + 12) == 0 )
    return -1;
  v2 = 0;
  if ( (*(_BYTE *)(a1 + 13) & 0x10) != 0 )
    v2 = _flush(a1);
  v3 = ftell(a1);
  if ( v3 != -1 )
    lseek(a1: *(_DWORD *)(a1 + 16), a2: v3, a3: 0);
  if ( a2 != 0 )
    v2 |= _close(a1: *(_DWORD *)(a1 + 16));
  if ( (*(_BYTE *)(a1 + 12) & 8) != 0 )
  {
    free(a1: *(_DWORD *)(a1 + 8));
    *(_DWORD *)(a1 + 8) = 0;
  }
  if ( (*(_BYTE *)(a1 + 13) & 8) != 0 )
  {
    _MkTmpFile(a1: v5, a2: *(unsigned __int8 *)(a1 + 25));
    remove(a1: v5);
  }
  return v2;
}
