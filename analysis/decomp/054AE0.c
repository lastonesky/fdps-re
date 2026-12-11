// __FDFS  @0x54AE0-0x54B2C
// Hex-Rays decompilation, verbatim.
int __fastcall _FDFS(__int64 a1)
{
  int v1; // ebx
  unsigned __int64 v2; // rax

  if ( (a1 & 0x7FF0000000000000LL) != 0 )
  {
    v1 = __CFADD__(a1, a1) << 31;
    v2 = 2 * a1 + 0x20000000;
    if ( HIDWORD(v2) == 0 || HIDWORD(v2) >= 0x8FE00000 )
    {
      LODWORD(v2) = v1 | 0x7F800000;
      return v2;
    }
    if ( HIDWORD(v2) >= 0x70200000 )
    {
      HIDWORD(v2) -= 1879048192;
      LODWORD(v2) = v1 | (v2 >> 30);
      return v2;
    }
  }
  LODWORD(v2) = 0;
  return v2;
}
