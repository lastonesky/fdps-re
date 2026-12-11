// docloseall  @0x54692-0x546ED
// Hex-Rays decompilation, verbatim.
int __cdecl docloseall(int a1)
{
  int v1; // ebx
  _DWORD *i; // eax
  _DWORD *v3; // esi
  unsigned int v4; // eax
  bool v5; // edx

  v1 = 0;
  for ( i = (_DWORD *)dword_6A300; i != nullptr; i = v3 )
  {
    v3 = (_DWORD *)*i;
    v4 = i[1];
    v5 = true;
    if ( (*(_BYTE *)(v4 + 13) & 0x40) == 0 )
    {
      if ( v4 < (unsigned int)&unk_61150 + 26 * a1 )
        continue;
      v5 = v4 >= (unsigned int)&unk_611D2;
    }
    ++v1;
    _shutdown_stream(a1: v4, a2: v5);
  }
  return v1;
}
