// __cvt  @0x559A3-0x55BA3
// Hex-Rays decompilation, verbatim.
int *__cdecl _cvt(double a1, int a2, int *a3, _DWORD *a4, int a5, int *a6)
{
  int v6; // ebx
  int v9; // edi
  int v10; // edi
  double v11; // rax
  int v13; // eax
  int *v14; // edi
  char *v15; // esi
  char v16; // al
  char v17; // al
  _BYTE v19[20]; // [esp+0h] [ebp-3Ch] BYREF
  double v20; // [esp+14h] [ebp-28h]
  int v21; // [esp+1Ch] [ebp-20h] BYREF
  _TBYTE v22; // [esp+22h] [ebp-1Ah] BYREF
  char v23; // [esp+2Ch] [ebp-10h]

  v6 = a2;
  *a4 = 0;
  *a3 = 0;
  if ( _Nan_Inf(a1: SLODWORD(a1), a2: SHIDWORD(a1), a3: a6) != 0 )
    return a6;
  *(_DWORD *)((char *)&v22 + 2) = 0;
  *(_DWORD *)((char *)&v22 + 6) = 0;
  if ( (HIDWORD(a1) & 0x7FFFFFFF) != 0 || LODWORD(a1) != 0 )
  {
    __asm
    {
      fldz
      fcomp   [ebp+arg_0]
      fnstsw  ax
    }
    if ( (_AX & 0x100) == 0 && (_AX & 0x4000) == 0 )
    {
      *a4 = -1;
      a1 = -a1;
    }
    frexp(x: a1, exponent: a3);
    v9 = *a3;
    if ( *a3 < 0 )
      v9 = -v9;
    v10 = (3 * v9 + 5) / 10;
    if ( *a3 < 0 )
      v10 = -v10;
    HIDWORD(v11) = a5;
    *a3 = v10;
    if ( a5 == 70 )
      v6 = v10 + a2;
    if ( v6 >= 0 )
    {
      if ( v6 > 16 )
        v6 = 16;
      BYTE4(v11) = 0;
      v23 = 0;
      LODWORD(v11) = modf(a1, a2: (int)&v21);
      v20 = v11;
      __asm
      {
        fld     [ebp+var_28]
        fldz
        fcompp
        fnstsw  ax
      }
      if ( (_AX & 0x4000) != 0 && v6 > v10 )
      {
        v6 = v10;
        v23 = 1;
      }
      v13 = Scale(a1: *a3, a2: a1, a3: v6, a4: (int)&v22 + 2);
      if ( v13 != 0 )
      {
        *a3 += v13;
        if ( a5 == 70 || v23 != 0 )
          v6 += v13;
        if ( v6 >= 1 )
        {
          if ( v6 > 16 )
            v6 = 16;
        }
        else
        {
          v6 = 1;
        }
        if ( Scale(a1: *a3, a2: a1, a3: v6, a4: (int)&v22 + 2) > 0 )
        {
          ++v6;
          ++*a3;
        }
      }
    }
    if ( ((SDWORD1(v22) >> 16)
        | (*(int *)((char *)&v22 + 2) >> 16)
        | (SLODWORD(v22) >> 16)
        | (*(int *)((char *)&v22 + 6) >> 16)) == 0 )
    {
      *a4 = 0;
      *a3 = 0;
      if ( a5 == 70 )
        v6 -= v10;
    }
  }
  if ( v6 >= 1 )
  {
    if ( v6 > 17 )
      v6 = 17;
  }
  else
  {
    v6 = 1;
  }
  v14 = a6;
  v15 = v19;
  _Bin2String(a1: (char *)&v22 + 2, a2: v19, a3: v6);
  do
  {
    v16 = *v15;
    *(_BYTE *)v14 = *v15;
    if ( v16 == 0 )
      break;
    v17 = v15[1];
    v15 += 2;
    *((_BYTE *)v14 + 1) = v17;
    v14 = (int *)((char *)v14 + 2);
  }
  while ( v17 != 0 );
  return a6;
}
