// fmt4hex  @0x4C644-0x4C6A6
// Hex-Rays decompilation, verbatim.
int __cdecl fmt4hex(int a1, const char *a2, int a3)
{
  unsigned int v3; // esi
  int result; // eax
  const char *v5; // edx
  char *v6; // ebx
  char *v7; // edx

  itoa(a1, a2, a3: 16);
  v3 = strlen(a2);
  result = a3 - 1;
  v5 = &a2[v3];
  v6 = (char *)&a2[a3 - 1];
  while ( v5 != a2 )
  {
    --v5;
    --v3;
    --result;
    *v6-- = *v5;
  }
  v7 = (char *)&a2[result];
  while ( result >= 0 )
  {
    --result;
    *v7-- = 48;
  }
  a2[a3] = 0;
  return result;
}
