// pickup  @0x56111-0x5612F
// Hex-Rays decompilation, verbatim.
char __cdecl pickup(char a1, int a2)
{
  char v2; // dl

  v2 = a1;
  if ( a1 == 92 || a1 == 47 )
  {
    if ( *(_BYTE *)a2 == 0 )
      *(_BYTE *)a2 = a1;
    return *(_BYTE *)a2;
  }
  return v2;
}
