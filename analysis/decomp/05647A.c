// frexp  @0x5647A-0x564F5
// Hex-Rays decompilation, verbatim.
void __cdecl frexp(double x, int *exponent)
{
  int v2; // edx

  v2 = 0;
  if ( (HIDWORD(x) & 0x7FFFFFFF) != 0 || LODWORD(x) != 0 )
    v2 = ((HIWORD(x) & 0x7FF0) >> 4) - 1022;
  *exponent = v2;
}
