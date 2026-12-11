// strchr  @0x55772-0x55790
// Hex-Rays decompilation, verbatim.
char *__cdecl strchr(char *a1, int a2)
{
  char *result; // eax
  char v3; // cl

  result = a1;
  while ( (unsigned __int8)*result != a2 )
  {
    v3 = *result++;
    if ( v3 == 0 )
      return nullptr;
  }
  return result;
}
