// sub_50359  @0x50359-0x50504
// Hex-Rays decompilation, verbatim.
int __usercall sub_50359@<eax>(
        unsigned __int64 a1@<edx:eax>,
        int a2@<ecx>,
        signed __int64 a3@<0:ebx, 4:esi>,
        _BYTE *a4@<ebp>)
{
  _BOOL1 v4; // cf
  unsigned __int16 v5; // si
  int v6; // ecx
  int v9; // edi
  int v10; // ecx
  __int16 v11; // di
  __int16 v12; // cx
  __int16 v13; // di
  unsigned int v14; // ecx
  unsigned __int64 v15; // rax
  int v16; // edi
  unsigned int v18; // eax
  unsigned __int64 v19; // kr08_8
  unsigned __int64 v20; // rax
  int v21; // edi
  __int16 v23; // di
  char v24; // cl
  _DWORD v26[3]; // [esp-20h] [ebp-20h]
  signed __int64 v27; // [esp-14h] [ebp-14h]
  __int16 v28; // [esp-Ch] [ebp-Ch]
  unsigned __int64 v29; // 0:ecx.4,4:esi.4
  unsigned __int64 v30; // 0:ecx.4,4:esi.4
  unsigned __int64 v31; // 0:esi.4,4:edi.4
  unsigned __int64 v32; // 0:esi.4,4:edi.4

  if ( a2 != 0 || __PAIR64__(a3, 0) != (HIDWORD(a3) & 0x7FFF0000) )
  {
    if ( a1 == 0 )
    {
      v4 = __CFADD__(WORD2(a3), WORD2(a3));
      v5 = 2 * WORD2(a3);
      if ( v5 == 0 )
        return a1;
      WORD2(a3) = (v5 >> 1) | (v4 << 15);
    }
    v6 = HIDWORD(a3);
    HIDWORD(a3) = a2;
    v9 = __ROL4__(((int)__ROL4__(v6, 16) >> 16) & 0x80007FFF, 16);
    v10 = __ROL4__((v6 >> 16) & 0x80007FFF, 16);
    LOWORD(v9) = v10 + v9;
    v11 = __ROL4__(v9, 16);
    v12 = __ROL4__(v10, 16);
    if ( v11 == 0 )
    {
      do
      {
        a1 *= 2LL;
        --v11;
      }
      while ( (a1 & 0x8000000000000000LL) == 0LL );
    }
    if ( v12 == 0 )
    {
      do
      {
        a3 *= 2LL;
        --v12;
      }
      while ( a3 >= 0 );
    }
    v13 = v11 - v12 + 0x3FFF;
    if ( v13 == 0x7FFF )
    {
      LODWORD(a1) = 0;
    }
    else if ( v13 >= -64 )
    {
      v28 = v13;
      v27 = a3;
      v14 = HIDWORD(a3);
      v31 = a1;
      LODWORD(a1) = 0;
      if ( v14 <= HIDWORD(a1) )
      {
        HIDWORD(a1) -= v14;
        LODWORD(a1) = 1;
      }
      v26[2] = a1;
      v26[1] = __PAIR64__(HIDWORD(a1), v31) / v14;
      v15 = ((v26[1] * (unsigned __int64)(unsigned int)a3) >> 32) + v26[1] * (unsigned __int64)v14;
      if ( (v26[2] & 1) != 0 )
        v15 += v27;
      LODWORD(v29) = -(v26[1] * a3);
      v16 = (v31 - __PAIR64__(HIDWORD(v15), (v26[1] * (_DWORD)a3 != 0) + (unsigned int)v15)) >> 32;
      for ( HIDWORD(v29) = v31 - ((v26[1] * (_DWORD)a3 != 0) + v15); v16 != 0; v16 += v4 )
      {
        --*(_QWORD *)&v26[1];
        v4 = __CFADD__(v27, v29);
        v29 += v27;
      }
      v32 = v29;
      if ( HIDWORD(v27) <= HIDWORD(v32) )
      {
        HIDWORD(v32) -= HIDWORD(v27);
        ++*(_QWORD *)&v26[1];
      }
      v18 = __PAIR64__(HIDWORD(v32), v29) / HIDWORD(v27);
      v26[0] = v18;
      if ( v18 != 0 )
      {
        v19 = v18 * (unsigned __int64)(unsigned int)a3;
        v20 = HIDWORD(v19) + v18 * (unsigned __int64)HIDWORD(v27);
        LODWORD(v30) = -(int)v19;
        v21 = (v32 - __PAIR64__(HIDWORD(v20), ((_DWORD)v19 != 0) + (unsigned int)v20)) >> 32;
        for ( HIDWORD(v30) = v32 - (((_DWORD)v19 != 0) + v20); v21 != 0; v21 += v4 )
        {
          v4 = (*(_QWORD *)v26)-- == 0;
          v26[2] -= v4;
          v4 = __CFADD__(v27, v30);
          v30 += v27;
        }
      }
      a1 = *(_QWORD *)v26;
      v23 = v28 - 1;
      if ( v26[2] & 1 )
      {
        HIDWORD(a1) = *(__int64 *)&v26[1] >> 1;
        LODWORD(a1) = *(__int64 *)v26 >> 1;
        v23 = v28;
      }
      if ( v23 <= 0 )
      {
        if ( v23 != 0 )
          v24 = -(char)v23;
        else
          v24 = 1;
        LODWORD(a1) = a1 >> v24;
      }
    }
    else
    {
      LODWORD(a1) = 0;
    }
  }
  else if ( a1 != 0 || 2 * WORD2(a3) != 0 )
  {
    sub_4EBBC(a1: 4u, a2: a4);
    LODWORD(a1) = 0;
  }
  else
  {
    sub_4EBBC(a1: 1u, a2: a4);
    LODWORD(a1) = 0;
  }
  return a1;
}
