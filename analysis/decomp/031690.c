// sub_31690  @0x31690-0x31922
// Hex-Rays decompilation, verbatim.
int __usercall sub_31690@<eax>(double a1@<edx:eax>, _BYTE *a2, int a3, int a4, float a5, int a6, int a7, float a8)
{
  int result; // eax
  float v9; // [esp+10h] [ebp-50h]
  float v10; // [esp+14h] [ebp-4Ch]
  float v11; // [esp+18h] [ebp-48h]
  float v12; // [esp+1Ch] [ebp-44h]
  char v13; // [esp+20h] [ebp-40h]
  int v14; // [esp+24h] [ebp-3Ch]
  int j; // [esp+28h] [ebp-38h]
  int i; // [esp+2Ch] [ebp-34h]
  int v17; // [esp+30h] [ebp-30h]
  int v18; // [esp+34h] [ebp-2Ch]
  int v19; // [esp+34h] [ebp-2Ch]
  int v20; // [esp+38h] [ebp-28h]
  int v21; // [esp+3Ch] [ebp-24h]
  int v22; // [esp+44h] [ebp-1Ch]
  int v23; // [esp+48h] [ebp-18h]

  v20 = 2000 - a4;
  LODWORD(a1) = sin(a1: a5);
  v10 = a1;
  LODWORD(a1) = cos(a1: a5);
  v9 = a1;
  LODWORD(a1) = sin(a1: a8);
  v11 = a1;
  LODWORD(a1) = cos(a1: a8);
  v12 = a1;
  result = -32 * a7;
  for ( i = -99; i < 99; ++i )
  {
    _CHP();
    v21 = (int)((double)(2000 * i) / ((double)(2000 - a4) * v9 + (double)i * v10));
    _CHP();
    v14 = (int)((double)a4 - (double)v21 * v10);
    v18 = 32 * v14 / v20 + 32;
    v21 *= 32;
    _CHP();
    v17 = (int)((double)(-5088 - 5088 * v14 / v20) * v12 + (double)v21 * v11);
    _CHP();
    v23 = (int)((double)(5088 * v14 / v20 + 5088) * v11 + (double)v21 * v12);
    _CHP();
    v22 = (int)((double)-v18 * v11);
    _CHP();
    v19 = (int)((double)v18 * v12);
    for ( j = -159; j < 159; ++j )
    {
      if ( v17 >= -32 * a6 && v17 <= 32 * (1272 - a6) && v23 >= -32 * a7 && v23 <= 32 * (792 - a7) )
        v13 = *(_BYTE *)(((v17 - (__CFSHL__(v17 >> 31, 7) + (v17 >> 31 << 7))) >> 7)
                       + 320 * ((v23 - (__CFSHL__(v23 >> 31, 7) + (v23 >> 31 << 7))) >> 7)
                       + 320 * ((a7 - (__CFSHL__(a7 >> 31, 2) + 4 * (a7 >> 31))) >> 2)
                       + a3
                       + ((a6 - (__CFSHL__(a6 >> 31, 2) + 4 * (a6 >> 31))) >> 2)
                       + 4);
      else
        v13 = 0;
      *a2 = v13;
      v17 += v19;
      v23 += v22;
      ++a2;
    }
    a2 += 2;
    result = i;
  }
  return result;
}
