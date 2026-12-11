// sub_509BF  @0x509BF-0x50AF2
// Hex-Rays decompilation, verbatim.
unsigned int __fastcall sub_509BF(unsigned int result, __int16 a2)
{
  int v3; // ebx
  _BOOL1 v4; // zf
  unsigned __int16 v5; // bx
  _BOOL1 v6; // sf
  __int16 v7; // bx
  int v8; // ecx
  char v9; // cc
  int v10; // eax
  unsigned int v11; // ecx
  _BOOL1 v12; // tt
  _BOOL1 v13; // zf
  _BOOL1 v14; // cf
  int v15; // esi
  int v16; // eax
  unsigned int v17; // esi
  _BOOL1 v18; // tt
  _BOOL1 v19; // zf

  _EDI = result;
  v3 = *(unsigned __int16 *)(result + 8);
  v4 = a2 == 1024;
  if ( a2 != 1024 )
    v4 = a2 == 2048;
  if ( v4 && (v3 & 0x8000) != 0 )
    a2 ^= 0xC00u;
  if ( a2 == 3072 )
    a2 = 1024;
  v5 = v3 & 0x7FFF;
  v6 = v5 < 0x403Fu;
  v7 = v5 - 16447;
  if ( v6 )
  {
    v8 = *(_DWORD *)result;
    v9 = ((__int16)(v7 + 32) < 0) ^ __OFADD__(32, v7);
    LOWORD(v3) = v7 + 32;
    if ( !v9 )
    {
      v10 = dword_5093F[v3];
      v11 = v10 & v8;
      *(_DWORD *)_EDI ^= v11;
      result = v10 + 1;
      if ( a2 == 1024 )
        return result;
      if ( a2 == 0 )
      {
        v11 *= 2;
        if ( result > v11 )
          return result;
        if ( result == v11 )
        {
          v12 = __CFSHL__(result, 1);
          result = __ROL4__(result, 1);
          if ( v12 )
            v13 = (result & *(_DWORD *)(_EDI + 4)) == 0;
          else
            v13 = (result & *(_DWORD *)_EDI) == 0;
          if ( v13 )
            return result;
          result = __ROR4__(result, 1);
        }
      }
      if ( v11 != 0 )
      {
        v14 = __CFADD__(result, *(_QWORD *)_EDI);
        *(_QWORD *)_EDI += result;
        if ( v14 )
        {
          __asm { rcr     dword ptr [edi+4], 1 }
          ++*(_WORD *)(_EDI + 8);
        }
      }
      return result;
    }
    *(_DWORD *)result = 0;
    v15 = *(_DWORD *)(result + 4);
    v9 = ((__int16)(v3 + 32) < 0) ^ __OFADD__(32, (_WORD)v3);
    LOWORD(v3) = v3 + 32;
    if ( v9 )
    {
      if ( a2 != 1024 && (a2 != 0 || (_WORD)v3 == 0xFFFF && (v15 != 0x80000000 || v8 != 0)) )
      {
        *(_DWORD *)(result + 4) = 0x80000000;
        *(_WORD *)(result + 8) |= 0x3FFFu;
      }
      else
      {
        *(_DWORD *)(result + 4) = 0;
        *(_WORD *)(result + 8) = 0;
        return 0;
      }
      return result;
    }
    v16 = dword_5093F[v3];
    v17 = v16 & v15;
    *(_DWORD *)(_EDI + 4) ^= v17;
    result = v16 + 1;
    if ( a2 == 1024 )
      return result;
    if ( a2 == 0 )
    {
      v18 = __CFSHL__(v8, 1);
      v8 = __ROL4__(v8, 1);
      v17 += v18 + v17;
      if ( result > v17 )
        return result;
      if ( result == v17 )
      {
        if ( v8 != 0 )
        {
LABEL_35:
          v14 = __CFADD__(result, *(_DWORD *)(_EDI + 4));
          *(_DWORD *)(_EDI + 4) += result;
          if ( v14 )
          {
            __asm { rcr     dword ptr [edi+4], 1 }
            ++*(_WORD *)(_EDI + 8);
          }
          return result;
        }
        v14 = __CFADD__(result, result);
        v19 = 2 * result == 0;
        result *= 2;
        if ( !v14 )
          v19 = (result & *(_DWORD *)(_EDI + 4)) == 0;
        if ( v19 )
          return result;
        result >>= 1;
      }
    }
    if ( (v17 | v8) == 0 )
      return result;
    goto LABEL_35;
  }
  return result;
}
