// __IOMode  @0x4E396-0x4E3EC
// Hex-Rays decompilation, verbatim.
int __cdecl _IOMode(int a1)
{
  char *v2; // eax
  char v3; // dl

  if ( a1 >= (unsigned int)dword_61364 )
    return 0;
  if ( a1 <= 5 )
  {
    v2 = (char *)off_613B8 + 4 * a1;
    v3 = v2[1];
    if ( (v3 & 0x40) == 0 )
    {
      v2[1] = v3 | 0x40;
      if ( isatty() )
        *((_BYTE *)off_613B8 + 4 * a1 + 1) |= 0x20u;
    }
  }
  return *((_DWORD *)off_613B8 + a1);
}
