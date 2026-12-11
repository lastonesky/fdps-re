// sub_47F70  @0x47F70-0x47FA4
// Hex-Rays decompilation, verbatim.
unsigned int __cdecl sub_47F70(int a1)
{
  return ((a1 & 0xFF0000u) >> 8) + ((unsigned __int8)a1 << 24) + ((a1 & 0xFF00) << 8) + ((a1 & 0xFF000000) >> 24);
}
