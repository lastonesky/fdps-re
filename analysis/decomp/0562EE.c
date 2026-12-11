// __Rnd2Int  @0x562EE-0x56359
// Hex-Rays decompilation, verbatim.
// Watcom v9-*1.5  32bit DOS runtime
unsigned int __fastcall _Rnd2Int(unsigned int result, _QWORD *a2)
{
  unsigned int v2; // ebp
  char v4; // cf
  unsigned int v5; // ebp
  int v6; // esi
  int v7; // et2
  int v8; // et2

  LODWORD(_RCX) = *(_DWORD *)result;
  v2 = *(_DWORD *)(result + 4) & 0xFFF00000;
  HIDWORD(_RCX) = v2 ^ *(_DWORD *)(result + 4) ^ 0x100000;
  v2 >>= 20;
  v4 = v2 < 0x433;
  v5 = v2 - 1075;
  if ( v5 != 0 )
  {
    if ( v4 | (v5 == 0) )
    {
      result = 0;
      v6 = 0;
      do
      {
        v4 = BYTE4(_RCX) & 1;
        HIDWORD(_RCX) >>= 1;
        v7 = v4 << 31;
        v4 = _RCX & 1;
        LODWORD(_RCX) = ((unsigned int)_RCX >> 1) | v7;
        v8 = v4 << 31;
        v4 = result & 1;
        result = (result >> 1) | v8;
        v6 += v4 + v6;
        ++v5;
      }
      while ( v5 != 0 );
      if ( result >= 0x80000000 && (result != 0x80000000 || v6 != 0 || (_RCX & 1) != 0) )
        ++_RCX;
    }
    else
    {
      do
      {
        LODWORD(_RCX) = 2 * _RCX;
        __asm { rcl     ebx, 1 }
        --v5;
      }
      while ( v5 != 0 );
    }
  }
  *a2 = _RCX;
  return result;
}
