// mem_putc  @0x42A9A-0x42AB1
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl mem_putc(_DWORD *a1, char a2)
{
  _BYTE *v3; // edx

  v3 = (_BYTE *)(*a1)++;
  *v3 = a2;
  ++a1[4];
  return a1;
}
