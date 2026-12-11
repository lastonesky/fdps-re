// getche  @0x5472F-0x5474A
// Hex-Rays decompilation, verbatim.
int getche()
{
  int result; // eax

  result = dword_60440;
  dword_60440 = 0;
  if ( result == 0 )
  {
    __asm { int     21h; DOS - KEYBOARD INPUT }
    return 0;
  }
  return result;
}
