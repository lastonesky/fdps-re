// sub_5062F  @0x5062F-0x5067F
// Hex-Rays decompilation, verbatim.
int __fastcall sub_5062F(int *a1)
{
  __int16 v1; // cx
  int result; // eax
  _BOOL1 v3; // zf
  __int16 v4; // cx
  int v5; // ebx
  unsigned int v6; // eax
  int v7; // ebx

  v1 = a1[2] & 0x7FFF;
  if ( v1 == 0 )
    return 0;
  v3 = v1 == 16382;
  v4 = v1 - 16382;
  if ( (a1[2] & 0x7FFFu) < 0x3FFE || v3 )
    return -__CFADD__(*((_BYTE *)a1 + 9), *((_BYTE *)a1 + 9));
  if ( v4 > 31 )
    return 0x80000000;
  HIBYTE(v4) = *((_BYTE *)a1 + 9);
  v5 = *a1;
  v6 = a1[1];
  v7 = (v6 << v4) | v5;
  result = (unsigned __int64)v6 << v4 >> 32;
  if ( __CFADD__(HIBYTE(v4), HIBYTE(v4)) )
  {
    if ( v7 != 0 )
      ++result;
    return -result;
  }
  return result;
}
