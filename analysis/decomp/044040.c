// __ExpandDGROUP  @0x44040-0x4419B
// Hex-Rays decompilation, verbatim.
int __usercall _ExpandDGROUP@<eax>(__int16 a1@<dx>, __int16 a2@<di>, unsigned int a3)
{
  int result; // eax
  unsigned int v4; // ebx
  unsigned int v5; // eax
  int *v6; // edx
  unsigned int v7; // ebx
  unsigned int v8; // eax
  int *v9; // ebx
  unsigned int v10; // eax
  int *v11; // ecx
  int *v12; // eax
  int *v13; // edx
  unsigned int v14; // eax
  int v15; // ecx

  if ( byte_6044E == 1 && byte_6044F == 0 || byte_6044E == 9 )
    return _CreateNewNHeap(a1, a2, a3);
  if ( dword_613C0 == 0 || dword_60420 == -2 )
    return 0;
  result = _AdjustAmount(a1: &a3);
  if ( result == 0 )
    return result;
  if ( (unsigned __int8)byte_6044E >= 2u && (unsigned __int8)byte_6044E <= 8u && byte_60450 == 0 )
    dword_60420 = __segmentlimit(__DS__) + 1;
  v4 = dword_60420 + a3;
  if ( dword_60420 + a3 < dword_60420 )
    v4 = 0xFFFFFFFE;
  v5 = _brk(a1: v4);
  if ( v5 == -1 )
    return 0;
  v6 = (int *)v5;
  if ( v5 > 0xFFFFFFF8 )
    return 0;
  if ( v4 <= v5 )
    return 0;
  v7 = v4 - v5;
  v8 = v7 - 4;
  a3 = v7;
  if ( v7 < 4 )
    return 0;
  v9 = (int *)dword_60388;
  a3 = v8;
  while ( v9 != nullptr )
  {
    v10 = v9[2];
    if ( v10 == 0 || v9 <= v6 && (unsigned int)v6 < v10 )
      break;
    v9 = (int *)v9[2];
  }
  if ( v9 == nullptr || (v11 = v6 - 1, v12 = (int *)((char *)v9 + *v9), v6 - 1 != v12) )
  {
    if ( a3 >= 0x38 )
    {
      v9 = v6;
      *v6 = a3;
      v13 = _LinkUpNewMHeap(a1: v6);
      a3 = *v13;
      goto LABEL_30;
    }
    return 0;
  }
  a3 += 4;
  *v9 += a3;
  v13 = v12;
  *(int *)((char *)v11 + a3) = -1;
LABEL_30:
  v14 = a3;
  LOBYTE(v14) = a3 | 1;
  *v13 = v14;
  v15 = v9[6];
  v9[5] = -1;
  v9[6] = v15 + 1;
  nfree(a1: (unsigned int)(v13 + 1));
  return 1;
}
