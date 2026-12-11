// __delay_init  @0x439F2-0x43A20
// Hex-Rays decompilation, verbatim.
void _delay_init()
{
  __asm { int     21h; DOS - GET CURRENT TIME }
  while ( 1 )
    __asm { int     21h; DOS - GET CURRENT TIME }
}
