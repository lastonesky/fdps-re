// sub_4432C  @0x4432C-0x44379
// Hex-Rays decompilation, verbatim.
__int16 __fastcall sub_4432C(int a1, int a2, int a3)
{
  __int16 result; // ax
  unsigned __int32 v4; // ecx

  __asm { int     21h; DOS - SET INTERRUPT VECTOR }
  dword_60410 = a3;
  word_60414 = __ES__;
  result = 9476;
  if ( byte_6044E < 3 )
  {
    __asm { int     21h; DOS - }
    v4 = __readcr0();
    __writecr0(v4 & 0xFFFFFFF9 | 4);
  }
  else
  {
    __asm { int     21h; DOS - SET INTERRUPT VECTOR }
    return sub_44379(a1: 9476);
  }
  return result;
}
