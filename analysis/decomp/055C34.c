// unknown_libname_2  @0x55C34-0x55C7F
// Hex-Rays decompilation, verbatim.
// Watcom v9-*1.5  32bit DOS runtime
__int64 __fastcall unknown_libname_2(_BYTE *a1, __int64 *a2)
{
  unsigned int v3; // ecx
  __int64 v4; // rax
  __int64 result; // rax

  v3 = 0;
  v4 = 0;
  while ( *a1 != 0 )
  {
    HIDWORD(v4) = (10 * __PAIR64__(HIDWORD(v4), v3)) >> 32;
    LOBYTE(v4) = *a1 & 0xF;
    HIDWORD(v4) = (v4 + (unsigned __int64)(10 * v3)) >> 32;
    v3 = v4 + 10 * v3;
    ++a1;
  }
  result = sub_55C7F(a1: v3, a2: HIDWORD(v4));
  *a2 = result;
  return result;
}
