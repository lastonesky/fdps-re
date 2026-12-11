// int386  @0x42FD8-0x43006
// Hex-Rays decompilation, verbatim.
int __cdecl int386(int a1, int a2, int a3)
{
  _BYTE v4[16]; // [esp+0h] [ebp-10h] BYREF

  segread(a1: v4);
  return int386x(a1, a2, a3, a4: v4);
}
