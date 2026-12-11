// evalflags  @0x4C58A-0x4C5ED
// Hex-Rays decompilation, verbatim.
char *__cdecl evalflags(char *a1, int a2)
{
  char v3; // bl
  char v4; // ch
  char v5; // bh

  *(_BYTE *)(a2 + 20) = 0;
  while ( 1 )
  {
    v3 = *a1;
    if ( *a1 == 45 )
    {
      *(_BYTE *)(a2 + 20) |= 8u;
      goto LABEL_13;
    }
    switch ( v3 )
    {
      case ' ':
        v5 = *(_BYTE *)(a2 + 20);
        if ( (v5 & 4) == 0 )
          *(_BYTE *)(a2 + 20) = v5 | 2;
LABEL_13:
        ++a1;
        break;
      case '#':
        *(_BYTE *)(a2 + 20) |= 1u;
        goto LABEL_13;
      case '+':
        v4 = *(_BYTE *)(a2 + 20) | 4;
        *(_BYTE *)(a2 + 20) = v4;
        *(_BYTE *)(a2 + 20) = v4 & 0xFD;
        goto LABEL_13;
      default:
        goto LABEL_11;
    }
  }
LABEL_11:
  if ( v3 == 48 )
  {
    *(_BYTE *)(a2 + 22) = 48;
    goto LABEL_13;
  }
  return a1;
}
