// isatty  @0x45919-0x45935
// Hex-Rays decompilation, verbatim.
bool isatty()
{
  __asm
  {
    int     21h; DOS - 2+ - IOCTL - GET DEVICE INFORMATION
    rcl     edx, 1
  }
  return (__ROR4__(_EDX, 1) & 0x80u) != 0;
}
