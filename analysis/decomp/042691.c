// __MkTmpFile  @0x42691-0x4270A
// Hex-Rays decompilation, verbatim.
int __cdecl _MkTmpFile(_BYTE *a1, int a2)
{
  unsigned int v2; // esi
  _BYTE *v3; // ebx
  int result; // eax
  int v5; // [esp-4h] [ebp-14h]

  v2 = sub_4BED2();
  *a1 = 116;
  v3 = a1 + 4;
  do
  {
    v5 = v2 & 0xF;
    v2 >>= 4;
    *v3-- = _hex(a1: v5);
  }
  while ( v3 != a1 );
  a1[5] = 95;
  a1[6] = _hex(a1: (a2 >> 4) & 0xF);
  result = _hex(a1: a2 & 0xF);
  a1[8] = 46;
  a1[9] = 116;
  a1[10] = 109;
  a1[11] = 112;
  a1[12] = 0;
  a1[7] = result;
  return result;
}
