// __set_binary  @0x43766-0x437D2
// Hex-Rays decompilation, verbatim.
int __cdecl _set_binary(int a1)
{
  char v1; // bh
  int v7; // [esp+0h] [ebp-Ch]

  _RAX = _IOMode(a1);
  LOBYTE(_RAX) = _RAX | 0x40;
  v1 = BYTE1(_RAX);
  _SetIOMode(a1, a2: _RAX);
  if ( (v1 & 0x20) == 0 )
    return 0;
  __asm
  {
    int     21h; DOS - 2+ - IOCTL - GET DEVICE INFORMATION
    rcl     edx, 1
  }
  _EDX = __ROR4__(_EDX, 1);
  LOWORD(v7) = _EDX;
  if ( _EDX < 0 )
    return _set_errno_dos(a1: (unsigned __int16)v7);
  LOWORD(_EDX) = (unsigned __int8)_EDX | 0x20;
  __asm
  {
    int     21h; DOS - 2+ - IOCTL - SET DEVICE INFORMATION
    rcl     edx, 1
  }
  v7 = __ROR4__(_EDX, 1);
  if ( v7 < 0 )
    return _set_errno_dos(a1: (unsigned __int16)v7);
  else
    return 0;
}
