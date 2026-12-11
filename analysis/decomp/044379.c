// sub_44379  @0x44379-0x44399
// Hex-Rays decompilation, verbatim.
__int16 sub_44379()
{
  __asm { int     21h; DOS - SET INTERRUPT VECTOR }
  dword_603D0 |= 4u;
  dword_603D0 &= ~2u;
  __asm { int     21h; DOS - }
  return 9525;
}
