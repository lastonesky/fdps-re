// _dos_setvect  @0x54CC1-0x54CF6
// Hex-Rays decompilation, verbatim.
__int16 __cdecl dos_setvect(char a1)
{
  __int16 result; // ax

  LOBYTE(result) = a1;
  if ( (unsigned __int8)byte_6044E < 2u || (unsigned __int8)byte_6044E > 8u )
  {
    HIBYTE(result) = 37;
    __asm { int     21h; DOS - SET INTERRUPT VECTOR }
  }
  else
  {
    __asm { int     21h; DOS - SET INTERRUPT VECTOR }
    return 9476;
  }
  return result;
}
