// sub_50DCB  @0x50DCB-0x50E46
// Hex-Rays decompilation, verbatim.
int __usercall sub_50DCB@<eax>(
        __int64 a1@<edx:eax>,
        unsigned int a2@<ecx>,
        unsigned int a3@<ebx>,
        __int16 a4@<di>,
        __int16 a5@<si>)
{
  unsigned int v5; // esi
  unsigned int v6; // edi
  _BOOL1 v7; // sf
  int v8; // esi
  int v9; // edi
  _BOOL1 v10; // cf
  int v12; // esi
  int v13; // ett

  v5 = a5 & 0x7FFF;
  v6 = a4 & 0x7FFF;
  v7 = v5 < v6;
  v8 = v5 - v6;
  if ( !v7 )
  {
    v9 = 0;
LABEL_3:
    v10 = a2 < HIDWORD(a1);
    if ( a2 == HIDWORD(a1) && (v10 = a3 < (unsigned int)a1, a3 == (_DWORD)a1) || v10 )
    {
LABEL_6:
      a1 -= __PAIR64__(a2, a3);
      v10 = true;
    }
    while ( 1 )
    {
      v9 += v10 + v9;
      if ( v8-- < 1 )
        break;
      v10 = __CFADD__(a1, a1);
      a1 *= 2;
      if ( v10 )
        goto LABEL_6;
      v10 = false;
      if ( a1 < 0 )
        goto LABEL_3;
    }
    v12 = 0;
    if ( a1 != 0 )
    {
      while ( a1 >= 0 )
      {
        v13 = (a1 + (unsigned __int64)(unsigned int)a1) >> 32;
        LODWORD(a1) = 2 * a1;
        HIDWORD(a1) += v13;
        --v12;
      }
    }
  }
  return a1;
}
