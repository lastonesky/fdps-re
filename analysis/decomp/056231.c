// stricmp  @0x56231-0x56272
// Hex-Rays decompilation, verbatim.
int __cdecl stricmp(unsigned __int8 *a1, unsigned __int8 *a2)
{
  unsigned __int8 v4; // bl
  unsigned __int8 v5; // bh

  while ( 1 )
  {
    v4 = *a1;
    v5 = *a2;
    if ( *a1 >= 0x41u && v4 <= 0x5Au )
      v4 += 32;
    if ( v5 >= 0x41u && v5 <= 0x5Au )
      v5 += 32;
    if ( v4 != v5 || v5 == 0 )
      break;
    ++a1;
    ++a2;
  }
  return v4 - v5;
}
