// sub_50833  @0x50833-0x508FA
// Hex-Rays decompilation, verbatim.
int __usercall sub_50833@<eax>(__int64 *a1@<eax>, _BYTE *a2@<ebp>)
{
  __int16 v2; // cx
  unsigned __int64 v3; // rax
  int v4; // esi
  _BOOL1 v5; // cf
  __int16 v6; // cx
  int result; // eax
  unsigned __int8 v8; // cl
  int v9; // [esp-4h] [ebp-10h]

  v2 = *((_WORD *)a1 + 4);
  v3 = *a1;
  v4 = -2048;
  if ( (v3 & 0x400) != 0 )
  {
    if ( (_DWORD)v3 << 22 == 0 )
      v4 = -4096;
    v5 = __CFADD__(v3, 2048);
    v3 += 2048LL;
    if ( v5 )
    {
      HIDWORD(v3) = 0x80000000;
      ++v2;
    }
  }
  LODWORD(v3) = v4 & v3;
  v6 = (v2 & 0x7FFF) - 15360;
  if ( (unsigned __int16)v6 >= 0x7FFu )
  {
    if ( (unsigned __int16)v6 < 0xC400u )
    {
      result = v3 >> 11;
      if ( v6 != 17407 )
      {
        v9 = result;
        sub_4EBBC(a1: 8u, a2);
        return v9;
      }
    }
    else if ( v6 < -52 )
    {
      return 0;
    }
    else
    {
      v8 = 12 - v6;
      if ( v8 >= 0x20u )
      {
        v8 -= 32;
        v4 = v3;
        v3 = HIDWORD(v3);
      }
      return ((unsigned int)(__PAIR64__(v3, v4) >> v8) + __PAIR64__(v3 >> (v8 & 0x1F), __PAIR64__(v3, v4) >> v8)) >> 32;
    }
  }
  else if ( v6 != 0 )
  {
    return v3 >> 11;
  }
  else
  {
    return v3 >> 12;
  }
  return result;
}
