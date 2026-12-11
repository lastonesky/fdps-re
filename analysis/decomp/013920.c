// sub_13920  @0x13920-0x13C1C
// Hex-Rays decompilation, verbatim.
int __cdecl sub_13920(int a1, int a2, int a3)
{
  double v3; // st7
  __int16 *v5; // [esp+0h] [ebp-24h]
  int v6; // [esp+4h] [ebp-20h]
  int v7; // [esp+4h] [ebp-20h]
  _BYTE *v8; // [esp+4h] [ebp-20h]
  int v9; // [esp+4h] [ebp-20h]
  int i; // [esp+8h] [ebp-1Ch]
  int j; // [esp+8h] [ebp-1Ch]
  int k; // [esp+8h] [ebp-1Ch]
  int m; // [esp+8h] [ebp-1Ch]
  int v14; // [esp+Ch] [ebp-18h]
  int v15; // [esp+10h] [ebp-14h]
  int v16; // [esp+14h] [ebp-10h]
  int v17; // [esp+14h] [ebp-10h]
  int v18; // [esp+18h] [ebp-Ch]
  int v19; // [esp+1Ch] [ebp-8h]

  v15 = 0;
  v5 = (__int16 *)sub_18BC0(a1);
  v14 = *v5;
  if ( a1 >= 14 && a1 <= 16 || a1 == 33 )
  {
    for ( i = 0; i < a2; ++i )
    {
      v6 = sub_2CFA0(a1: *(unsigned __int8 *)(i + a3));
      v18 = *(unsigned __int16 *)(v6 + 64);
      v19 = *(unsigned __int16 *)(v6 + 66);
      if ( v19 / 3 <= v18 )
      {
        if ( v19 / 2 <= v18 )
          v16 = 0;
        else
          v16 = 3;
      }
      else
      {
        v16 = 8;
      }
      if ( (*(_BYTE *)(v6 + 52) & 1) != 0 )
        v16 *= 2;
      v15 += v16;
    }
  }
  else
  {
    switch ( a1 )
    {
      case 17:
        for ( j = 0; j < a2; ++j )
        {
          v7 = sub_2CFA0(a1: *(unsigned __int8 *)(j + a3));
          if ( sub_27810(a1: *(unsigned __int8 *)(j + a3), a2: 0) != 0 && *(_BYTE *)(v7 + 39) == 0 )
            v15 += 6;
        }
        break;
      case 18:
        return sub_13C20(a1: a2, a2: a3, a3: 37, a4: 10);
      case 24:
        for ( k = 0; k < a2; ++k )
        {
          v8 = (_BYTE *)sub_2CFA0(a1: *(unsigned __int8 *)(k + a3));
          if ( v8[37] != 0 || v8[38] != 0 || v8[39] != 0 )
            v15 += 6;
        }
        break;
      case 19:
        return sub_13C20(a1: a2, a2: a3, a3: 38, a4: 10);
      case 20:
        sub_13C20(a1: a2, a2: a3, a3: 34, a4: 4);
        sub_13C20(a1: a2, a2: a3, a3: 35, a4: 4);
        return sub_13C20(a1: a2, a2: a3, a3: 36, a4: 4);
      default:
        for ( m = 0; m < a2; ++m )
        {
          if ( a1 != 11 && a1 != 10 || !sub_12550(a1: *(unsigned __int8 *)(m + a3)) )
          {
            v9 = sub_2CFA0(a1: *(unsigned __int8 *)(m + a3));
            if ( *(__int16 *)(v9 + 64) >= v14 )
              v17 = 8;
            else
              v17 = 24;
            if ( *(_BYTE *)(v9 + 8) == 0 )
            {
              v3 = (double)v17 * dbl_61571;
              _CHP(a1: v5);
              v17 = (int)v3;
            }
            v15 += v17;
          }
        }
        break;
    }
  }
  return v15;
}
