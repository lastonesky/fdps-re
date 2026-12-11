// sub_447F2  @0x447F2-0x4482D
// Hex-Rays decompilation, verbatim.
int sub_447F2()
{
  unsigned int v0; // kr00_4
  int result; // eax

  v0 = __readeflags();
  _disable();
  sub_4463C(a1: 0);
  result = 9480;
  __asm { int     21h; DOS - SET INTERRUPT VECTOR }
  _disable();
  if ( (v0 & 0x200) != 0 )
    _enable();
  __writeeflags(v0);
  return result;
}
