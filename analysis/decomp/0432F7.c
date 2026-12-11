// getch  @0x432F7-0x43312
// Hex-Rays decompilation, verbatim.
int getch()
{
  int result; // eax

  result = dword_60440;
  dword_60440 = 0;
  if ( result == 0 )
  {
    __asm { int     21h; DOS - KEYBOARD INPUT, NO ECHO }
    return 0;
  }
  return result;
}
