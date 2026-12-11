// sub_49D40  @0x49D40-0x49DB8
// Hex-Rays decompilation, verbatim.
int __cdecl sub_49D40(char *a1)
{
  char *v2; // edi
  char v3; // al
  char v4; // al
  int result; // eax
  unsigned int v6; // kr04_4
  unsigned int v7; // edx
  unsigned int v8; // kr08_4

  v2 = aSample;
  do
  {
    v3 = *a1;
    *v2 = *a1;
    if ( v3 == 0 )
      break;
    v4 = a1[1];
    a1 += 2;
    v2[1] = v4;
    v2 += 2;
  }
  while ( v4 != 0 );
  result = 0;
  v6 = strlen(aSample) + 1;
  v7 = v6 - 2;
  if ( v6 != 2 )
  {
    while ( 1 )
    {
      result = (unsigned __int8)aSample[v7];
      if ( result == 92 )
        break;
      if ( result == 46 )
      {
        BYTE1(result) = 0;
        aSample[v7] = 0;
        return result;
      }
      if ( --v7 == 0 )
        return result;
    }
    result = 0;
    v8 = strlen(aSample) + 1;
    if ( v7 == v8 - 2 )
      aSample[v8 - 2] = 0;
  }
  return result;
}
