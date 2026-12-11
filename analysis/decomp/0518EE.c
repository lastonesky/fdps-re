// __init_80x87  @0x518EE-0x51915
// Hex-Rays decompilation, verbatim.
char _init_80x87()
{
  char result; // al

  __asm { finit }
  result = 2;
  if ( -(1.0 / 0.0) != 1.0 / 0.0 )
    result = 3;
  __asm { finit }
  return result;
}
