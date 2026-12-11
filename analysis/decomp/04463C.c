// sub_4463C  @0x4463C-0x4466C
// Hex-Rays decompilation, verbatim.
char __cdecl sub_4463C(int a1)
{
  unsigned int v1; // kr00_4
  char result; // al
  _UNKNOWN *retaddr; // [esp+10h] [ebp+4h]

  v1 = __readeflags();
  _disable();
  __outbyte(0x43u, 0x36u);
  dword_605EA = a1;
  __outbyte(0x40u, a1);
  result = BYTE1(a1);
  __outbyte(0x40u, BYTE1(a1));
  _disable();
  if ( (BYTE1(retaddr) & 2) != 0 )
    _enable();
  __writeeflags(v1);
  return result;
}
