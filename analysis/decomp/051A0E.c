// strncpy  @0x51A0E-0x51A3F
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl strncpy(_BYTE *a1, char *a2, unsigned int a3)
{
  _BYTE *i; // eax
  char v6; // cl

  for ( i = a1; a3 != 0; ++i )
  {
    v6 = *a2;
    if ( *a2 == 0 )
      break;
    ++a2;
    --a3;
    *i = v6;
  }
  memset(i, 0, a3);
  return a1;
}
