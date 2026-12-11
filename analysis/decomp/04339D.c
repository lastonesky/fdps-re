// __STK  @0x4339D-0x433BB
// Hex-Rays decompilation, verbatim.
__int16 __fastcall _STK(unsigned int a1)
{
  char *v1; // eax
  _UNKNOWN *retaddr; // [esp+0h] [ebp+0h] BYREF

  if ( a1 >= (unsigned int)&retaddr || (unsigned int)(v1 = (char *)&retaddr - a1) <= dword_60430 )
  {
    LOWORD(v1) = __SS__;
    if ( __SS__ == word_603BC )
      LOWORD(v1) = _STKOVERFLOW();
  }
  return (__int16)v1;
}
