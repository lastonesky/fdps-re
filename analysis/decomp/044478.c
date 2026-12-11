// __rest_8087  @0x44478-0x44480
// Hex-Rays decompilation, verbatim.
int __cdecl _rest_8087(int a1)
{
  int result; // eax

  result = a1;
  __asm { frstor  byte ptr [eax] }
  return result;
}
