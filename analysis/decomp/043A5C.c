// __MemAllocator  @0x43A5C-0x43AFF
// Hex-Rays decompilation, verbatim.
unsigned int *__fastcall _MemAllocator(int a1, __int16 a2, _DWORD *a3)
{
  _BOOL1 v3; // cf
  unsigned int v4; // eax
  unsigned int v5; // eax
  unsigned int *v6; // esi
  unsigned int v7; // edi
  unsigned int v8; // edx
  unsigned int v10; // edx
  unsigned int v11; // ecx
  unsigned int *v12; // edi
  unsigned int v13; // ebx
  unsigned int *v14; // eax
  unsigned int v15; // esi

  __DS__ = a2;
  if ( a1 == 0 )
    return nullptr;
  v3 = __CFADD__(a1, 7);
  v4 = a1 + 7;
  if ( v3 )
    return nullptr;
  LOBYTE(v4) = v4 & 0xFC;
  v5 = v4 >= 0xC ? v4 - 12 + 12 : 12;
  if ( v5 > *MK_FP(a2, a3 + 5) )
    return nullptr;
  v6 = (unsigned int *)*MK_FP(a2, a3 + 3);
  v7 = *MK_FP(a2, a3 + 4);
  if ( v5 <= v7 )
  {
    v6 = (unsigned int *)*MK_FP(a2, a3 + 10);
    v7 = 0;
  }
  while ( 1 )
  {
    v8 = *v6;
    if ( v5 <= *v6 )
      break;
    v7 = v8 + (v7 >= v8 ? v7 - v8 : 0);
    v6 = (unsigned int *)v6[2];
    if ( v6 == a3 + 8 )
    {
      a3[5] = v7;
      return nullptr;
    }
  }
  v10 = v8 - v5;
  a3[4] = v7;
  ++a3[6];
  v11 = v6[2];
  if ( v10 < 0xC )
  {
    --a3[7];
    v14 = v6;
    v15 = v6[1];
    *(_DWORD *)(v15 + 8) = v11;
    *(_DWORD *)(v11 + 4) = v15;
    a3[3] = v15;
    v6 = v14;
  }
  else
  {
    v12 = (unsigned int *)((char *)v6 + v5);
    a3[3] = (char *)v6 + v5;
    *v12 = v10;
    *v6 = v5;
    v13 = v6[1];
    v12[1] = v13;
    v12[2] = v11;
    *(_DWORD *)(v13 + 8) = (char *)v6 + v5;
    *(_DWORD *)(v11 + 4) = (char *)v6 + v5;
  }
  *v6 |= 1u;
  return v6 + 1;
}
