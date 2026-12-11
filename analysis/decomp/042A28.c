// outp  @0x42A28-0x42A32
// Hex-Rays decompilation, verbatim.
unsigned __int8 __cdecl outp(unsigned __int16 a1, unsigned __int8 a2)
{
  unsigned __int8 result; // al

  result = a2;
  __outbyte(a1, a2);
  return result;
}
