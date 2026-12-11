// __close  @0x4BFD0-0x4C005
// Hex-Rays decompilation, verbatim.
int __usercall _close@<eax>(int _EAX@<eax>, int a2)
{
  BYTE1(_EAX) = 62;
  __asm
  {
    int     21h; DOS - 2+ - CLOSE A FILE WITH HANDLE
    rcl     eax, 1
  }
  if ( (int)__ROR4__(_EAX, 1) < 0 )
  {
    _set_errno(a1: 4);
    return -1;
  }
  else
  {
    _SetIOMode(a1: a2, a2: 0);
    return 0;
  }
}
