// _Scale10V  @0x558B0-0x559A3
// Hex-Rays decompilation, verbatim.
__int64 __cdecl Scale10V(double a1, int a2)
{
  int v2; // eax
  __int16 *v3; // eax
  int v4; // edx
  double v5; // st7
  int v6; // ebx
  double v7; // st7
  __int64 result; // rax
  double v9; // [esp+0h] [ebp-18h]

  if ( a1 == dbl_63878 )
  {
    LODWORD(a1) = dword_63888;
    v2 = dword_6388C;
  }
  else
  {
    if ( a1 != dbl_63880 )
      goto LABEL_6;
    LODWORD(a1) = dword_63890;
    v2 = dword_63894;
  }
  HIDWORD(a1) = v2;
LABEL_6:
  v3 = (__int16 *)&unk_638A0;
  if ( a2 >= 0 )
  {
    v4 = a2;
    if ( a2 > 308 )
    {
      v5 = a1 * dbl_638A2;
      v4 = a2 - 216;
      goto LABEL_11;
    }
  }
  else
  {
    v4 = -a2;
    if ( -a2 > 308 )
    {
      v5 = a1 / dbl_638A2;
      v4 -= 216;
LABEL_11:
      a1 = v5;
    }
  }
  v9 = 1.0;
  while ( 1 )
  {
    v6 = *v3;
    if ( v4 >= v6 )
    {
      v4 -= v6;
      v9 = v9 * *(double *)(v3 + 1);
    }
    if ( v4 == 0 )
      break;
    if ( *v3 != 1 )
      v3 += 5;
  }
  if ( a2 >= 0 )
    v7 = a1 * v9;
  else
    v7 = a1 / v9;
  *(double *)&result = v7;
  return result;
}
