// __qwrite  @0x5474A-0x547C3
// Hex-Rays decompilation, verbatim.
int __cdecl _qwrite(int a1, int a2, int a3)
{
  int v5; // edx
  int v8; // eax
  int v9; // edi

  _EAX = _IOMode(a1);
  if ( (_EAX & 0x80u) != 0 )
  {
    LOWORD(_EAX) = 16898;
    _DX = 0;
    __asm
    {
      int     21h; DOS - 2+ - MOVE FILE READ/WRITE POINTER (LSEEK)
      rcl     dx, 1
    }
    v5 = (unsigned __int16)__ROR2__(_DX, 1) << 16;
    LOWORD(v5) = 16898;
    if ( v5 < 0 )
      return _set_errno_dos(a1: (unsigned __int16)v5);
  }
  BYTE1(_EAX) = 64;
  __asm
  {
    int     21h; DOS - 2+ - WRITE TO FILE WITH HANDLE
    rcl     eax, 1
  }
  v8 = __ROR4__(_EAX, 1);
  LOWORD(v5) = v8;
  v9 = v8;
  if ( v8 < 0 )
    return _set_errno_dos(a1: (unsigned __int16)v5);
  if ( v8 != a3 )
    _set_errno(a1: 12);
  return v9;
}
