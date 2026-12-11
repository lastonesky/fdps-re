// __Slash_C  @0x5539E-0x553CB
// Hex-Rays decompilation, verbatim.
_BYTE *__usercall _Slash_C@<eax>(char a1@<dl>, _BYTE *a2, char a3)
{
  if ( a3 != 0 )
  {
    *a2 = 47;
  }
  else
  {
    __asm { int     21h; DOS - 2+ internal - GET SWITCHAR/AVAILDEV }
    *a2 = a1;
  }
  a2[1] = 99;
  a2[2] = 0;
  return a2;
}
