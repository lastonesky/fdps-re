// sub_50734  @0x50734-0x507B4
// Hex-Rays decompilation, verbatim.
int __usercall sub_50734@<eax>(__int64 a1@<edx:eax>, int a2@<ebx>, _BYTE *a3@<ebp>)
{
  int v3; // ecx
  signed __int64 v4; // rax
  int v5; // ecx
  _BOOL1 v6; // zf
  int v7; // et0
  unsigned int v9; // [esp-8h] [ebp-8h]

  v3 = HIDWORD(a1);
  v4 = a1 << 11;
  v5 = v3 >> 20;
  LOWORD(v5) = v5 & 0x7FF;
  if ( (_WORD)v5 != 0 )
  {
    if ( (_WORD)v5 == 2047 )
    {
      LOWORD(v5) = 0x7FFF;
      v6 = (v4 & 0x7FFFFFFF00000000LL) == 0;
      if ( (v4 & 0x7FFFFFFF00000000LL) == 0 )
        v6 = (_DWORD)v4 == 0;
      if ( !v6 )
      {
        v9 = v4;
        sub_4EBBC(a1: 1u, a2: a3);
        v4 = __PAIR64__(HIDWORD(v4), v9) | 0x4000000000000000LL;
      }
    }
    else
    {
      LOWORD(v5) = v5 + 15360;
    }
    HIDWORD(v4) |= 0x80000000;
  }
  else if ( v4 != 0 )
  {
    LOWORD(v5) = 15361;
    if ( HIDWORD(v4) == 0 )
    {
      v7 = v4;
      LODWORD(v4) = 0;
      HIDWORD(v4) = v7;
      LOWORD(v5) = 15329;
    }
    while ( v4 >= 0 )
    {
      v4 *= 2LL;
      LOWORD(v5) = v5 - 1;
    }
  }
  else
  {
    v5 = 0;
  }
  *(_QWORD *)a2 = v4;
  *(_WORD *)(a2 + 8) = ((unsigned __int16)(2 * v5) >> 1) | (__CFADD__(v5, v5) << 15);
  return v4;
}
