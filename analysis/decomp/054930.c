// ltoa  @0x54930-0x54965
// Hex-Rays decompilation, verbatim.
char *__cdecl ltoa(int a1, char *a2, unsigned int a3)
{
  unsigned int v3; // edx
  char *v4; // eax

  v3 = a1;
  v4 = a2;
  if ( a3 == 10 && a1 < 0 )
  {
    v3 = -a1;
    v4 = a2 + 1;
    *a2 = 45;
  }
  ultoa(a1: v3, a2: v4, a3);
  return a2;
}
