// forcedecpt  @0x54A67-0x54AB3
// Hex-Rays decompilation, verbatim.
const char *__cdecl forcedecpt(const char *a1, int a2)
{
  const char *result; // eax
  char v3; // dh
  const char *v4; // edx
  char v5; // cl
  char *v6; // eax

  result = a1;
  if ( (*(_BYTE *)(a2 + 20) & 1) == 0 )
  {
    while ( 1 )
    {
      v3 = *result;
      if ( *result == 0 || v3 == 101 || v3 == 69 )
        break;
      ++result;
    }
    v4 = result;
    v5 = *(_BYTE *)(a2 + 21);
    v6 = (char *)(result - 1);
    if ( v5 == 71 || v5 == 103 )
    {
      while ( *v6 == 48 )
        --v6;
    }
    if ( *v6 != 46 )
      ++v6;
    strcpy(v6, v4);
  }
  return result;
}
