// lseek  @0x43404-0x4344F
// Hex-Rays decompilation, verbatim.
int __usercall lseek@<eax>(int _EAX@<eax>, int a2, __int16 a3, char a4)
{
  int v5; // eax
  int v7; // [esp+0h] [ebp-Ch]

  LOBYTE(_EAX) = a4;
  BYTE1(_EAX) = 66;
  __asm { int     21h; DOS - 2+ - MOVE FILE READ/WRITE POINTER (LSEEK) }
  LOWORD(v7) = _EAX;
  HIWORD(v7) = a3;
  __asm { rcl     eax, 1 }
  v5 = __ROR4__(_EAX, 1);
  if ( v5 >= 0 )
    return v7;
  _set_errno_dos(a1: (unsigned __int16)v5);
  return -1;
}
