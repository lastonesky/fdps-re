// __brk  @0x4E4DD-0x4E59F
// Hex-Rays decompilation, verbatim.
int __usercall _brk@<eax>(int a1@<edx>, int a2@<ecx>, unsigned int a3@<ebx>, unsigned __int16 a4@<di>, unsigned int a5)
{
  int v5; // eax
  unsigned int v6; // ebp
  int v7; // eax
  int result; // eax

  v5 = a5;
  if ( a5 < dword_60434 )
    goto LABEL_9;
  if ( byte_6044E != 0 )
  {
    a3 = (a5 + 4095) >> 12;
    if ( a3 == 0 )
      a3 = 0xFFFFF;
    LOBYTE(a1) = byte_6044E;
    if ( byte_6044E == 1 && byte_6044F == 1 )
      a3 <<= 8;
    _EAX = __DS__;
  }
  else
  {
    v6 = (a5 + 15) >> 4;
    if ( v6 == 0 )
      v6 = 0xFFFFFFF;
    v7 = __DS__;
    BYTE1(v7) = -19;
    __asm { int     21h; DOS - Novell NetWare - CLEAR FILE }
    _EAX = v7 << 31;
    if ( (_EAX | a4) < 0 )
    {
      a3 = v6;
      BYTE1(_EAX) = 74;
      __asm
      {
        int     21h; DOS - 2+ - ADJUST MEMORY BLOCK SIZE (SETBLOCK)
        rcl     eax, 1
      }
      v5 = __ROR4__(_EAX, 1);
      if ( v5 < 0 )
        goto LABEL_9;
    }
    _EAX = __DS__;
    a3 = v6;
  }
  BYTE1(_EAX) = 74;
  __asm
  {
    int     21h; DOS - 2+ - ADJUST MEMORY BLOCK SIZE (SETBLOCK)
    rcl     eax, 1
  }
  v5 = __ROR4__(_EAX, 1);
  if ( v5 < 0 )
  {
LABEL_9:
    *(_DWORD *)sub_545F7(a1: v5, a2: a1, a3, a4: a2) = 5;
    return -1;
  }
  result = dword_60420;
  dword_60420 = a5;
  return result;
}
