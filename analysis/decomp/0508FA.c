// sub_508FA  @0x508FA-0x5093F
// Hex-Rays decompilation, verbatim.
signed int __fastcall sub_508FA(signed int result, int a2)
{
  int v2; // ecx
  signed int v3; // eax

  v2 = result >> 23;
  LOWORD(v2) = (unsigned __int8)(result >> 23);
  if ( (unsigned __int8)(result >> 23) != 0 )
  {
    v3 = result << 8;
    if ( (_BYTE)v2 == 0xFF )
    {
      LOWORD(v2) = -1;
      v3 &= ~0x80000000;
      if ( v3 != 0 )
        v3 |= 0x40000000u;
    }
    else
    {
      LOWORD(v2) = v2 + 16256;
    }
    LOWORD(v2) = ((unsigned __int16)(2 * v2) >> 1) | (__CFADD__(v2, v2) << 15);
    result = v3 | 0x80000000;
  }
  *(_DWORD *)a2 = 0;
  *(_DWORD *)(a2 + 4) = result;
  *(_WORD *)(a2 + 8) = v2;
  return result;
}
