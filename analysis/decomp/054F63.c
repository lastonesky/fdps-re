// _FtoS  @0x54F63-0x551B3
// Hex-Rays decompilation, verbatim.
void __cdecl FtoS(char *a1, _DWORD *a2, int a3, char a4, int a5, int a6, int a7, char a8, unsigned __int8 a9)
{
  double v9; // rcx
  double v10; // rax
  char *v11; // eax
  char v12; // ch
  long double v13; // st7
  int v14; // ebx
  double v15; // rax
  _BYTE *v16; // edx
  char *v17; // eax
  char *v18; // edx
  int v19; // ebx
  char v20[20]; // [esp+0h] [ebp-48h] BYREF
  double v21; // [esp+14h] [ebp-34h]
  double v22; // [esp+1Ch] [ebp-2Ch]
  long double v23; // [esp+24h] [ebp-24h]
  int v24; // [esp+2Ch] [ebp-1Ch] BYREF
  int v25; // [esp+30h] [ebp-18h] BYREF
  int v26; // [esp+34h] [ebp-14h]
  unsigned __int8 v27; // [esp+38h] [ebp-10h]

  HIDWORD(v10) = a2[1];
  HIDWORD(v9) = *a2;
  if ( _Nan_Inf(a1: *a2, a2: HIDWORD(v10), a3: v20) != 0 )
  {
    v11 = a1;
    for ( HIDWORD(v9) = 0; ; ++HIDWORD(v9) )
    {
      v12 = v20[HIDWORD(v9)];
      if ( v12 == 0 )
        break;
      if ( SHIDWORD(v9) < a5 )
        *v11 = v12;
      ++v11;
    }
  }
  else
  {
    v27 = a9;
    if ( a9 == 71 )
    {
      v23 = fabs(*(double *)a2);
      if ( (HIDWORD(v23) & 0x7FFFFFFF) != 0 || LODWORD(v23) != 0 )
      {
        v13 = __FYL2X__(v23, 0.3010299956639811952);
        v23 = v13;
        v9 = v13;
        LODWORD(v10) = floor(a1: v13);
        v22 = v10;
        _CHP();
        v26 = (int)v13;
        if ( (int)v13 >= -4 && (int)v13 < a3 )
        {
          if ( v23 >= 0.0 )
            ++v26;
          v27 = 70;
          a3 -= v26;
          a6 = 0;
        }
        else
        {
          v27 = 69;
        }
      }
      else
      {
        a6 = 0;
        v27 = 70;
      }
    }
    if ( v27 == 69 && (-a3 >= a6 || a3 + 2 <= a6) )
      goto LABEL_21;
    v14 = a3;
    if ( a9 == 69 )
    {
      if ( a6 <= 0 )
      {
        if ( a6 < 0 )
          v14 = a6 + a3;
      }
      else
      {
        v14 = a3 + 1;
      }
    }
    v21 = *(double *)a2;
    if ( ((HIDWORD(v21) & 0x7FFFFFFF) != 0 || LODWORD(v21) != 0) && v27 != 69 && a6 != 0 )
    {
      HIDWORD(v15) = LODWORD(v21);
      LODWORD(v15) = Scale10V(a1: v21, a2: a6);
      v22 = v15;
      v21 = v15;
    }
    _cvt(a1: v21, a2: v14, a3: (int)&v25, a4: (int)&v24, a5: v27, a6: (int)v20);
    v16 = a1;
    if ( v24 != 0 )
    {
      v16 = a1 + 1;
      *a1 = 45;
    }
    else if ( a4 != 0 )
    {
      v16 = a1 + 1;
      *a1 = 43;
    }
    if ( v27 == 69 )
    {
      v17 = DoFFormat(a1: v16, a2: v20, a3: a6, a4: v14 - a6);
      v18 = v17;
      v19 = v17 - a1;
      if ( a8 != 0 && v19 < a5 )
      {
        v18 = v17 + 1;
        ++v19;
        *v17 = a8;
      }
      if ( (HIDWORD(v21) & 0x7FFFFFFF) != 0 || LODWORD(v21) != 0 )
        v25 -= a6;
      HIDWORD(v9) = DoEFormat(a1: v18, a2: v25, a3: a7, a4: a5 - v19) + v19;
    }
    else if ( a5 >= v14 + v25 + 1 + v16 - a1 )
    {
      HIDWORD(v9) = DoFFormat(a1: v16, a2: v20, a3: v25, a4: v14) - a1;
    }
    else
    {
      HIDWORD(v9) = a5 + 1;
    }
  }
  if ( SHIDWORD(v9) <= a5 )
  {
    AdjField(a1, a2: SHIDWORD(v9), a3: a5);
LABEL_49:
    JUMPOUT(0x54F58);
  }
LABEL_21:
  memset(a1: SHIDWORD(v9), a2: (int)a1, a3: 42, a4: a5);
  goto LABEL_49;
}
