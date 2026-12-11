// memmove  @0x3D284-0x3D2D6
// Hex-Rays decompilation, verbatim.
char *__cdecl memmove(char *a1, char *a2, unsigned int a3)
{
  char *result; // eax
  char *v4; // esi
  char *v5; // edi
  unsigned int i; // ecx
  int v7; // ecx
  _BYTE *v8; // esi
  _BYTE *v9; // edi

  result = a1;
  if ( a2 != a1 )
  {
    if ( a2 >= a1 || &a2[a3] <= a1 )
    {
      qmemcpy(a1, a2, a3);
    }
    else
    {
      v4 = &a2[a3 - 2];
      v5 = &a1[a3 - 2];
      for ( i = a3 >> 1; i != 0; --i )
      {
        *(_WORD *)v5 = *(_WORD *)v4;
        v4 -= 2;
        v5 -= 2;
      }
      v7 = a3 & 1;
      v8 = v4 + 1;
      v9 = v5 + 1;
      while ( v7 != 0 )
      {
        *v9-- = *v8--;
        --v7;
      }
    }
  }
  return result;
}
