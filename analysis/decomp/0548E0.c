// ultoa  @0x548E0-0x54930
// Hex-Rays decompilation, verbatim.
char *__cdecl ultoa(unsigned int a1, char *a2, unsigned int a3)
{
  char *v4; // esi
  char *v5; // ecx
  int v6; // et2
  char v7; // al
  char v9; // [esp+1h] [ebp-33h] BYREF
  int v10; // [esp+24h] [ebp-10h]

  v4 = a2;
  v5 = &v9;
  do
  {
    v6 = a1 % a3;
    a1 /= a3;
    v10 = v6;
    *v5++ = Alphabet_0[v6];
  }
  while ( a1 != 0 );
  do
  {
    v7 = *--v5;
    *v4++ = *v5;
  }
  while ( v7 != 0 );
  return a2;
}
