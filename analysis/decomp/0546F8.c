// __flushall  @0x546F8-0x5472F
// Hex-Rays decompilation, verbatim.
int __cdecl _flushall(int a1)
{
  _DWORD *v1; // ebx
  int v2; // esi
  int v3; // eax

  v1 = (_DWORD *)dword_6A300;
  v2 = 0;
  while ( v1 != nullptr )
  {
    v3 = v1[1];
    if ( (a1 & *(_DWORD *)(v3 + 12)) != 0 )
    {
      ++v2;
      if ( (*(_BYTE *)(v3 + 13) & 0x10) != 0 )
        _flush(a1: v1[1]);
    }
    v1 = (_DWORD *)*v1;
  }
  return v2;
}
