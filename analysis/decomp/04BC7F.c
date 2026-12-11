// __chktty  @0x4BC7F-0x4BCB2
// Hex-Rays decompilation, verbatim.
void __cdecl _chktty(int a1)
{
  char v1; // dl

  if ( (*(_BYTE *)(a1 + 13) & 0x20) == 0 && isatty() )
  {
    v1 = *(_BYTE *)(a1 + 13) | 0x20;
    *(_BYTE *)(a1 + 13) = v1;
    if ( (v1 & 7) == 0 )
      *(_BYTE *)(a1 + 13) = v1 | 2;
  }
}
