// __filbuf  @0x4BDE8-0x4BE17
// Hex-Rays decompilation, verbatim.
int __cdecl _filbuf(int *a1)
{
  int v2; // ecx

  if ( _fill_buffer(a1) == 0 )
    return -1;
  v2 = *a1 + 1;
  --a1[1];
  *a1 = v2;
  return *(unsigned __int8 *)(v2 - 1);
}
