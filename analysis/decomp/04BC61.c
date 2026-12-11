// __purgefp  @0x4BC61-0x4BC7F
// Hex-Rays decompilation, verbatim.
void _purgefp()
{
  int v0; // ebx

  while ( dword_6A2FC != 0 )
  {
    v0 = *(_DWORD *)dword_6A2FC;
    free(a1: dword_6A2FC);
    dword_6A2FC = v0;
  }
  JUMPOUT(0x4BC5F);
}
