// sub_5067F  @0x5067F-0x506EE
// Hex-Rays decompilation, verbatim.
int __fastcall sub_5067F(int *a1)
{
  unsigned __int16 v1; // cx
  _BOOL1 v2; // sf
  __int16 v3; // cx
  int v4; // ebx
  unsigned int v5; // eax
  _BOOL1 v6; // cf
  char v7; // ch
  char v8; // ch
  int result; // eax

  v1 = a1[2] & 0x7FFF;
  v2 = v1 < 0x3FFEu;
  v3 = v1 - 16382;
  if ( v2 )
    return 0;
  if ( v3 > 32 || (char)v3 > 31 )
    return 0x80000000;
  HIBYTE(v3) = (*((_BYTE *)a1 + 9) >> 1) | 0x1F;
  v4 = *a1;
  v5 = a1[1];
  HIBYTE(v3) = (HIBYTE(v3) >> 1) | (__CFADD__(v4, v4) << 7);
  if ( (_BYTE)v3 == 32 )
  {
    v6 = __CFADD__(HIBYTE(v3), HIBYTE(v3));
    v7 = 2 * HIBYTE(v3);
  }
  else
  {
    v7 = 2 * HIBYTE(v3);
    v6 = __CFADD__(v5 << v3, v5 << v3);
    v5 = (unsigned __int64)v5 << v3 >> 32;
  }
  v8 = ((v6 << 7) | 0x7F) & v7;
  result = __CFADD__(v8, v8) + v5;
  if ( __CFADD__(2 * v8, 2 * v8) )
    return -result;
  return result;
}
