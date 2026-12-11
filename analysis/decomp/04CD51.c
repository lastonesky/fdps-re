// _nmsize  @0x4CD51-0x4CD5E
// Hex-Rays decompilation, verbatim.
int __cdecl nmsize(int a1)
{
  int v1; // eax

  v1 = *(_DWORD *)(a1 - 4);
  LOBYTE(v1) = v1 & 0xFE;
  return v1 - 4;
}
