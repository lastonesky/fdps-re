// strcmp  @0x42D50-0x42DFC
// Hex-Rays decompilation, verbatim.
int __cdecl strcmp(unsigned int *a1, unsigned int *a2)
{
  unsigned int *v2; // edx
  unsigned int *v3; // ebx
  unsigned int v4; // eax
  unsigned int v5; // ecx
  int result; // eax
  _BOOL1 v7; // cf
  unsigned int v8; // eax
  unsigned int v9; // ecx

  v2 = a2;
  v3 = a1;
  if ( a1 == a2 )
    return 0;
  while ( 1 )
  {
    v4 = *v3;
    v5 = *v2;
    if ( *v2 != *v3 )
      break;
    if ( (~v5 & (v4 - 16843009) & 0x80808080) != 0 )
      return 0;
    v4 = v3[1];
    v5 = v2[1];
    if ( v5 != v4 )
      break;
    if ( (~v5 & (v4 - 16843009) & 0x80808080) != 0 )
      return 0;
    v4 = v3[2];
    v5 = v2[2];
    if ( v5 != v4 )
      break;
    if ( (~v5 & (v4 - 16843009) & 0x80808080) != 0 )
      return 0;
    v4 = v3[3];
    v5 = v2[3];
    if ( v5 != v4 )
      break;
    v3 += 4;
    v2 += 4;
    if ( (~v5 & (v4 - 16843009) & 0x80808080) != 0 )
      return 0;
  }
  v7 = (unsigned __int8)v4 < (unsigned __int8)v5;
  if ( (_BYTE)v4 != (_BYTE)v5 )
    goto LABEL_18;
  if ( (_BYTE)v4 == 0 )
    return 0;
  v7 = BYTE1(v4) < BYTE1(v5);
  if ( BYTE1(v4) == BYTE1(v5) )
  {
    if ( BYTE1(v4) == 0 )
      return 0;
    v8 = HIWORD(v4);
    v9 = HIWORD(v5);
    v7 = (unsigned __int8)v8 < (unsigned __int8)v9;
    if ( (_BYTE)v8 == (_BYTE)v9 )
    {
      if ( (_BYTE)v8 != 0 )
      {
        v7 = BYTE1(v8) < BYTE1(v9);
        goto LABEL_18;
      }
      return 0;
    }
  }
LABEL_18:
  result = -v7;
  LOBYTE(result) = result | 1;
  return result;
}
