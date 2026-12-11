// __sys_fini_387_emulator  @0x44399-0x44413
// Hex-Rays decompilation, verbatim.
void __fastcall _sys_fini_387_emulator(int a1, __int16 a2)
{
  if ( byte_60418 == 1 )
  {
    if ( byte_60450 != 0 )
    {
      sub_4444E(a1: byte_6044E);
    }
    else if ( byte_6044E == 9 )
    {
      (*(void (__fastcall **)(int, __int16, _DWORD))(dword_603AC + 48))(a1: 3586, a2, a3: 0);
    }
    else if ( byte_6044E != 0 )
    {
      if ( byte_6044E == 1 )
      {
        _unhook387(a1: 0, a2: word_603B0);
      }
      else if ( (unsigned __int8)_unhook387(a1: byte_6044E, a2: 0) != 1 )
      {
        sub_44413();
      }
    }
    else
    {
      __asm { int     21h; DOS - Novell Advanced NetWare 2.0+ - FILE SERVER FILE COPY }
    }
    byte_60418 = 0;
  }
}
