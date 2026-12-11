// pcopy  @0x5601E-0x56073
// Hex-Rays decompilation, verbatim.
int __cdecl pcopy(_DWORD *a1, void *a2, const void *a3, int a4)
{
  unsigned int v5; // edx

  if ( a1 == nullptr )
    return (int)a2;
  v5 = a4 - (_DWORD)a3;
  *a1 = a2;
  if ( (unsigned int)(a4 - (_DWORD)a3) >= 0x93 )
    v5 = 146;
  qmemcpy(a2, a3, v5);
  *((_BYTE *)a2 + v5) = 0;
  return (int)a2 + v5 + 1;
}
