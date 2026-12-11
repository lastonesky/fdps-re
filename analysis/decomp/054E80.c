// DoFFormat  @0x54E80-0x54EF3
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl DoFFormat(_BYTE *a1, char *a2, int a3, int a4)
{
  _BYTE *v4; // eax
  int v6; // esi
  signed int v7; // ebx
  char v9; // cl
  _BYTE *v10; // eax
  char v11; // ch

  v4 = a1;
  v6 = a3;
  v7 = a4;
  if ( a4 != 0 || a3 > 0 )
  {
    while ( v6 > 0 )
    {
      v9 = *a2;
      if ( *a2 == 0 )
        break;
      ++a2;
      --v6;
      *v4++ = v9;
    }
    for ( ; v6 > 0; ++v4 )
    {
      --v6;
      *v4 = 48;
    }
    *v4 = 46;
    v10 = v4 + 1;
    if ( a4 > 0 )
    {
      do
      {
        if ( v6 == 0 )
          break;
        ++v6;
        *v10++ = 48;
        --v7;
      }
      while ( v7 != 0 );
    }
    if ( v7 > 0 )
    {
      do
      {
        v11 = *a2;
        if ( *a2 == 0 )
          break;
        ++a2;
        *v10++ = v11;
        --v7;
      }
      while ( v7 != 0 );
      memset(v10, 48, v7);
    }
    JUMPOUT(0x54E7D);
  }
  *a1 = 48;
  a1[1] = 46;
  return a1 + 2;
}
