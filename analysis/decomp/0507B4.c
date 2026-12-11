// sub_507B4  @0x507B4-0x50833
// Hex-Rays decompilation, verbatim.
unsigned int __fastcall sub_507B4(int a1)
{
  int v2; // edx
  unsigned int v3; // eax
  unsigned int v4; // ecx
  _BOOL1 v5; // cf
  unsigned int result; // eax
  __int16 v7; // bx
  __int16 v8; // cx
  unsigned __int64 v9; // rt0

  v2 = -256;
  v3 = *(_DWORD *)(a1 + 4);
  v4 = v3 << 25;
  LOWORD(v4) = *(_WORD *)(a1 + 8);
  if ( (v3 & 0x80) != 0 )
  {
    if ( v3 << 25 == 0 && *(_DWORD *)a1 == 0 )
      v2 = -512;
    v5 = __CFADD__(v3, 256);
    v3 += 256;
    if ( v5 )
    {
      v3 = 0x80000000;
      LOWORD(v4) = v4 + 1;
    }
  }
  result = v2 & v3;
  v7 = v4;
  v8 = v4 & 0x7FFF;
  if ( v8 != 0 )
  {
    if ( v8 == 0x7FFF )
    {
      return ((((2 * result) >> 8) | 0xFF000000) >> 1) | (__CFADD__(v7, v7) << 31);
    }
    else
    {
      LOWORD(v4) = v8 - 16256;
      if ( (v4 & 0x8000u) == 0 )
      {
        if ( (__int16)v4 < 255 )
        {
          LODWORD(v9) = 2 * result;
          HIDWORD(v9) = v4;
          return ((unsigned int)(v9 >> 8) >> 1) | (__CFADD__(v7, v7) << 31);
        }
        else
        {
          return (__CFADD__(v7, v7) << 31) | 0x7F800000;
        }
      }
      else
      {
        return 0;
      }
    }
  }
  return result;
}
