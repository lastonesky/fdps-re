// __qread  @0x4BD32-0x4BD5D
// Hex-Rays decompilation, verbatim.
int __fastcall _qread(int _EAX)
{
  int result; // eax

  BYTE1(_EAX) = 63;
  __asm
  {
    int     21h; DOS - 2+ - READ FROM FILE WITH HANDLE
    rcl     eax, 1
  }
  result = __ROR4__(_EAX, 1);
  if ( result < 0 )
    return _set_errno_dos(a1: (unsigned __int16)result);
  return result;
}
