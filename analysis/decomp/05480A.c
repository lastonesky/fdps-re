// utoa  @0x5480A-0x5485C
// Hex-Rays decompilation, verbatim.
char *__cdecl utoa(unsigned int a1, char *a2, unsigned int a3)
{
  char *v4; // esi
  char *v5; // ecx
  char v6; // dl
  char v8; // [esp+1h] [ebp-33h] BYREF
  int v9; // [esp+24h] [ebp-10h]

  v4 = a2;
  v5 = &v8;
  do
  {
    v9 = a1 / a3;
    *v5 = Alphabet[a1 % a3];
    a1 = v9;
    ++v5;
  }
  while ( v9 != 0 );
  do
  {
    v6 = *--v5;
    *v4++ = *v5;
  }
  while ( v6 != 0 );
  return a2;
}
