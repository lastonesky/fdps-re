// sub_44B34  @0x44B34-0x44B49
// Hex-Rays decompilation, verbatim.
void __cdecl sub_44B34(unsigned int a1)
{
  _UNKNOWN *retaddr; // [esp+4h] [ebp+4h]

  _disable();
  if ( (BYTE1(retaddr) & 2) != 0 )
    _enable();
  __writeeflags(a1);
}
