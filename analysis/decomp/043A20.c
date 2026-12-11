// __delay  @0x43A20-0x43A5C
// Hex-Rays decompilation, verbatim.
int __cdecl _delay(int a1)
{
  unsigned int v1; // esi
  int result; // eax

  if ( a1 != 0 )
  {
    v1 = (dword_69EA8 * a1 + 500) / 0x3E8u;
    if ( v1 == 0 )
      v1 = 1;
    result = 0;
    do
    {
      BYTE1(result) = 44;
      __asm { int     21h; DOS - GET CURRENT TIME }
      --v1;
    }
    while ( v1 != 0 );
  }
  return result;
}
