// unlink  @0x547C3-0x547E5
// Hex-Rays decompilation, verbatim.
int __fastcall unlink(int _EAX)
{
  int v2; // eax

  BYTE1(_EAX) = 65;
  __asm
  {
    int     21h; DOS - 2+ - DELETE A FILE (UNLINK)
    rcl     eax, 1
  }
  v2 = __ROR4__(_EAX, 1);
  if ( v2 >= 0 )
    return 0;
  else
    return _set_errno_dos(a1: (unsigned __int16)v2);
}
