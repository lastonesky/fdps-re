// floor  @0x55813-0x55858
// Hex-Rays decompilation, verbatim.
void __cdecl floor(double a1)
{
  int v1[2]; // [esp+0h] [ebp-14h] BYREF

  modf(a1, a2: (int)v1);
}
