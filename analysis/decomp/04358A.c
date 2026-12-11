// sopen  @0x4358A-0x43766
// Hex-Rays decompilation, verbatim.
int __cdecl sopen(_BYTE *a1, __int16 a2, char a3, int a4)
{
  int v6; // eax
  unsigned __int16 v7; // di
  int v14; // eax
  int v20; // eax
  int v21; // eax
  int v22; // ebx
  int v23; // eax
  int v24; // [esp+0h] [ebp-18h]
  int v25; // [esp+4h] [ebp-14h]

  while ( *a1 == 32 )
    ++a1;
  v25 = -1;
  v24 = a2 & 0x83;
  _EAX = (unsigned __int8)(a3 | a2 & 0x83);
  BYTE1(_EAX) = 61;
  __asm
  {
    int     21h; DOS - 2+ - OPEN DISK FILE WITH HANDLE
    rcl     eax, 1
  }
  v6 = __ROR4__(_EAX, 1);
  v7 = v6;
  if ( v6 >= 0 )
    v25 = (unsigned __int16)v6;
  if ( (a2 & 3) != 0 && v25 != -1 )
  {
    _EAX = isatty(a1: v25);
    if ( _EAX == 0 )
    {
      if ( (a2 & 0x400) != 0 )
      {
        BYTE1(_EAX) = 62;
        __asm
        {
          int     21h; DOS - 2+ - CLOSE A FILE WITH HANDLE
          rcl     eax, 1
        }
        _set_errno(a1: 7);
        return -1;
      }
      if ( (a2 & 0x40) != 0 )
      {
        BYTE1(_EAX) = 64;
        __asm
        {
          int     21h; DOS - 2+ - WRITE TO FILE WITH HANDLE
          rcl     eax, 1
        }
        _EAX = __ROR4__(_EAX, 1);
        v7 = _EAX;
        if ( _EAX < 0 )
        {
          BYTE1(_EAX) = 62;
          __asm
          {
            int     21h; DOS - 2+ - CLOSE A FILE WITH HANDLE
            rcl     eax, 1
          }
          return _set_errno_dos(a1: v7);
        }
      }
    }
  }
  if ( v25 == -1 )
  {
    if ( (a2 & 0x20) == 0 || v7 != 2 )
      return _set_errno_dos(a1: v7);
    v14 = a4;
    if ( a4 == 0 )
      v14 = 384;
    _EAX = dword_613BC ^ v14;
    BYTE1(_EAX) = 60;
    __asm
    {
      int     21h; DOS - 2+ - CREATE A FILE WITH HANDLE (CREAT)
      rcl     eax, 1
    }
    _EAX = __ROR4__(_EAX, 1);
    v7 = _EAX;
    if ( _EAX < 0 )
      return _set_errno_dos(a1: v7);
    BYTE1(_EAX) = 62;
    __asm
    {
      int     21h; DOS - 2+ - CLOSE A FILE WITH HANDLE
      rcl     eax, 1
    }
    _EAX = __ROR4__(_EAX, 1);
    v7 = _EAX;
    if ( _EAX < 0 )
      return _set_errno_dos(a1: v7);
    LOBYTE(_EAX) = a3 | v24;
    BYTE1(_EAX) = 61;
    __asm
    {
      int     21h; DOS - 2+ - OPEN DISK FILE WITH HANDLE
      rcl     eax, 1
    }
    v20 = __ROR4__(_EAX, 1);
    v7 = v20;
    if ( v20 < 0 )
      return _set_errno_dos(a1: v7);
    v25 = (unsigned __int16)v20;
  }
  v21 = _IOMode(a1: v25);
  LOBYTE(v21) = v21 & 0x3C;
  v22 = v21;
  if ( isatty(a1: v25) != 0 )
    BYTE1(v22) |= 0x20u;
  LOBYTE(v24) = a2 & 3;
  if ( v24 == 2 )
    LOBYTE(v22) = v22 | 3;
  if ( v24 == 0 )
    LOBYTE(v22) = v22 | 1;
  if ( v24 == 1 )
    LOBYTE(v22) = v22 | 2;
  if ( (a2 & 0x10) != 0 )
    LOBYTE(v22) = v22 | 0x80;
  v23 = v22;
  if ( (a2 & 0x300) != 0 )
  {
    if ( (a2 & 0x200) != 0 )
      goto LABEL_37;
  }
  else if ( dword_61359 == 512 )
  {
LABEL_37:
    LOBYTE(v23) = v22 | 0x40;
    v22 = v23;
  }
  _SetIOMode(a1: v25, a2: v22);
  return v25;
}
