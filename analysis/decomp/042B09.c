// strcat  @0x42B09-0x42B42
// Hex-Rays decompilation, verbatim.
const char *__cdecl strcat(const char *a1, char *a2)
{
  char *v3; // edi
  char v4; // al
  char v5; // al

  v3 = (char *)&a1[strlen(a1)];
  do
  {
    v4 = *a2;
    *v3 = *a2;
    if ( v4 == 0 )
      break;
    v5 = a2[1];
    a2 += 2;
    v3[1] = v5;
    v3 += 2;
  }
  while ( v5 != 0 );
  return a1;
}
