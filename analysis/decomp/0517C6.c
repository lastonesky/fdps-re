// __hook387  @0x517C6-0x51897
// Hex-Rays decompilation, verbatim.
char __fastcall _hook387(int a1, __int16 a2)
{
  char v3; // ah
  unsigned __int32 v4; // eax

  __asm { int     2Fh; - Multiplex - MS WINDOWS - ENHANCED WINDOWS INSTALLATION CHECK }
  if ( a1 != 0 || a2 != 0 )
  {
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    dos_setvect(a1: 7, a2: _int7, a3: (unsigned __int16)__CS__);
    v3 = *MK_FP(a2, a1 + 64);
    *MK_FP(a2, a1 + 62) = 1;
    *MK_FP(a2, a1 + 64) = v3 | 4;
    v4 = __readcr0();
    LOBYTE(v4) = v4 | 4;
    __writecr0(v4);
    __asm { int     21h; DOS - GET DOS VERSION }
    byte_61444 = 1;
  }
  return 0;
}
