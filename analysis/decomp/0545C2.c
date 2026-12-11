// strncmp  @0x545C2-0x545F7
// Hex-Rays decompilation, verbatim.
int __cdecl strncmp(_BYTE *a1, _BYTE *a2, int a3)
{
  while ( 1 )
  {
    if ( a3 == 0 )
      return 0;
    if ( *a1 != *a2 )
      break;
    if ( *a1 == 0 )
      return 0;
    ++a1;
    ++a2;
    --a3;
  }
  return (unsigned __int8)*a1 - (unsigned __int8)*a2;
}
