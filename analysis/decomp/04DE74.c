// _SplitParms  @0x4DE74-0x4DF59
// Hex-Rays decompilation, verbatim.
int __cdecl SplitParms(_BYTE *a1, int a2, _DWORD *a3)
{
  int v4; // ecx
  char v5; // dl
  _BYTE *v6; // edi
  _BYTE *v7; // edx
  char v8; // bh
  char v9; // bl
  char v10; // bl

  v4 = 0;
  while ( 1 )
  {
    while ( 1 )
    {
      v5 = *a1;
      if ( *a1 != 32 && v5 != 9 )
        break;
      ++a1;
    }
    if ( v5 == 0 )
      break;
    if ( v5 == 34 )
    {
      v6 = ++a1;
      v7 = a1;
      while ( 1 )
      {
        v8 = *a1;
        if ( *a1 == 34 || v8 == 0 )
          break;
        if ( v8 == 92 )
        {
          v9 = a1[1];
          if ( v9 == 34 || v9 == 92 )
            ++a1;
        }
        if ( a2 != 0 )
          *v7++ = *a1++;
        else
          ++a1;
      }
    }
    else
    {
      v6 = a1;
      v7 = a1;
      while ( 1 )
      {
        v10 = *a1;
        if ( *a1 == 0 || v10 == 32 || v10 == 9 )
          break;
        if ( v10 == 92 && a1[1] == 34 )
          ++a1;
        if ( a2 != 0 )
          *v7++ = *a1++;
        else
          ++a1;
      }
    }
    if ( a2 != 0 )
    {
      *(_DWORD *)(a2 + 4 * v4++) = v6;
      if ( *a1 == 0 )
      {
        *v7 = 0;
        break;
      }
      ++a1;
      *v7 = 0;
    }
    else
    {
      ++v4;
      if ( *a1 == 0 )
        break;
      ++a1;
    }
  }
  *a3 = a1;
  return v4;
}
