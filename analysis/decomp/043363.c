// strupr  @0x43363-0x43382
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl strupr(_BYTE *a1)
{
  _BYTE *i; // eax
  unsigned __int8 v2; // dl

  for ( i = a1; *i != 0; ++i )
  {
    v2 = *i - 97;
    if ( v2 <= 0x19u )
      *i = v2 + 65;
  }
  return a1;
}
