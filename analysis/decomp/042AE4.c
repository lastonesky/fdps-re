// strcpy  @0x42AE4-0x42B09
// Hex-Rays decompilation, verbatim.
char *__cdecl strcpy(char *a1, char *a2)
{
  char *v2; // eax
  char v4; // cl
  char v5; // cl

  v2 = a1;
  do
  {
    v4 = *a2;
    *v2 = *a2;
    if ( v4 == 0 )
      break;
    v5 = a2[1];
    a2 += 2;
    v2[1] = v5;
    v2 += 2;
  }
  while ( v5 != 0 );
  return a1;
}
