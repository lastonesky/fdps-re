// strnicmp  @0x51916-0x51979
// Hex-Rays decompilation, verbatim.
int __cdecl strnicmp(unsigned __int8 *a1, unsigned __int8 *a2, int a3)
{
  unsigned __int8 v7; // cl
  unsigned __int8 v8; // [esp+0h] [ebp-8h]

  while ( 1 )
  {
    if ( a3 == 0 )
      return 0;
    v7 = *a1;
    v8 = *a2;
    if ( *a1 >= 0x41u && v7 <= 0x5Au )
      v7 += 32;
    if ( v8 >= 0x41u && v8 <= 0x5Au )
      v8 += 32;
    if ( v7 != v8 )
      break;
    if ( v8 == 0 )
      return 0;
    ++a1;
    ++a2;
    --a3;
  }
  return v7 - v8;
}
