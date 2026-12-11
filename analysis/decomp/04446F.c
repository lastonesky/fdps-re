// __save_8087  @0x4446F-0x44478
// Hex-Rays decompilation, verbatim.
int __cdecl _save_8087(int a1)
{
  int result; // eax

  result = a1;
  __asm { fsave   byte ptr [eax] }
  return result;
}
