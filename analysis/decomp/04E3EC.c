// __SetIOMode  @0x4E3EC-0x4E402
// Hex-Rays decompilation, verbatim.
void *__cdecl _SetIOMode(int a1, int a2)
{
  int v2; // edx
  void *result; // eax

  v2 = a2;
  result = off_613B8;
  BYTE1(v2) = BYTE1(a2) | 0x40;
  *((_DWORD *)off_613B8 + a1) = v2;
  return result;
}
