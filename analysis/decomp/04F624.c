// sub_4F624  @0x4F624-0x4F6A5
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F624@<al>(
        int ebx0@<ebx>,
        int ebp0@<ebp>,
        int edi0@<edi>,
        int a1,
        __int16 a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        int a13,
        int a14,
        __int16 a15)
{
  char result; // al

  switch ( ebx0 )
  {
    case 0:
      *(_BYTE *)(edi0 + ebp0 + 37) ^= 0x80u;
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    case 1:
      *(_BYTE *)(edi0 + ebp0 + 37) &= ~0x80u;
      result = sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
      break;
    default:
      abort();
  }
  return result;
}
