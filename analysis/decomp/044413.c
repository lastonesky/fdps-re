// sub_44413  @0x44413-0x4444E
// Hex-Rays decompilation, verbatim.
__int16 sub_44413()
{
  __int16 result; // ax
  unsigned __int32 v1; // ecx

  result = 9476;
  __asm { int     21h; DOS - SET INTERRUPT VECTOR }
  if ( byte_6044E >= 3 )
    return sub_4444E(a1: 9476);
  v1 = __readcr0();
  v1 &= 0xFFFFFFF9;
  LOWORD(v1) = word_60416 | v1;
  __writecr0(v1);
  return result;
}
