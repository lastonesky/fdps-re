// __InitFiles  @0x54603-0x54678
// Hex-Rays decompilation, verbatim.
void _InitFiles()
{
  _DWORD *v0; // esi
  int *v1; // ebx
  int v2; // eax

  v0 = &unk_61150;
  byte_61191 = byte_61191 & 0xF8 | 4;
  while ( v0[3] != 0 )
  {
    v1 = (int *)nmalloc(a1: 8u);
    if ( v1 == nullptr )
    {
      v1 = (int *)malloc(a1: 8);
      if ( v1 == nullptr )
        _fatal_runtime_error(a1: (int)aNotEnoughMemor);
    }
    v2 = dword_6A300;
    v1[1] = (int)v0;
    dword_6A300 = (int)v1;
    v0 = (_DWORD *)((char *)v0 + 26);
    *v1 = v2;
  }
  dword_6A2FC = 0;
}
