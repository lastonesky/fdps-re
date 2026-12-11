// __freefp  @0x4BC2A-0x4BC61
// Hex-Rays decompilation, verbatim.
int *__cdecl _freefp(int a1)
{
  int *i; // edx
  int *result; // eax
  int v3; // ecx
  int v4; // edx

  for ( i = &dword_6A300; ; i = (int *)*i )
  {
    result = (int *)*i;
    if ( *i == 0 )
      break;
    v3 = result[1];
    if ( a1 == v3 )
    {
      *(_BYTE *)(a1 + 12) = *(_BYTE *)(v3 + 12) | 3;
      *i = *result;
      v4 = dword_6A2FC;
      dword_6A2FC = (int)result;
      *result = v4;
      return result;
    }
  }
  return result;
}
