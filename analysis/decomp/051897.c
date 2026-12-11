// __unhook387  @0x51897-0x518ED
// Hex-Rays decompilation, verbatim.
char __fastcall _unhook387(int a1, __int16 a2)
{
  char v3; // bl
  unsigned __int32 v4; // eax

  if ( byte_61445 != 0 )
  {
    __asm { int     2Fh }
    __asm { int     2Fh }
    return 1;
  }
  else
  {
    if ( byte_61444 != 0 )
    {
      v3 = *MK_FP(a2, a1 + 64);
      *MK_FP(a2, a1 + 62) = byte_61445;
      *MK_FP(a2, a1 + 64) = v3 & 0xFB;
      v4 = __readcr0();
      LOBYTE(v4) = v4 & 0xFB;
      __writecr0(v4);
      __asm { int     21h; DOS - GET DOS VERSION }
    }
    return 0;
  }
}
