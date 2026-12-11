// sub_12230  @0x12230-0x12550
// Hex-Rays decompilation, verbatim.
int __cdecl sub_12230(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-84h]
  int v4; // [esp+4h] [ebp-80h]
  _BYTE *v5; // [esp+8h] [ebp-7Ch]
  int v6; // [esp+Ch] [ebp-78h]
  int v7; // [esp+10h] [ebp-74h]
  int v8; // [esp+14h] [ebp-70h]
  unsigned __int8 *v9; // [esp+18h] [ebp-6Ch]
  int v10; // [esp+1Ch] [ebp-68h]
  int v11; // [esp+20h] [ebp-64h]
  int v12; // [esp+24h] [ebp-60h]
  int v13; // [esp+28h] [ebp-5Ch]
  int v14; // [esp+2Ch] [ebp-58h]
  int v15; // [esp+30h] [ebp-54h]
  signed int v16; // [esp+34h] [ebp-50h]
  int v17; // [esp+38h] [ebp-4Ch]
  int i; // [esp+3Ch] [ebp-48h]
  int v19; // [esp+40h] [ebp-44h]
  int v20; // [esp+44h] [ebp-40h]
  int v21; // [esp+48h] [ebp-3Ch]
  int j; // [esp+4Ch] [ebp-38h]
  int v23; // [esp+50h] [ebp-34h]
  int v24; // [esp+54h] [ebp-30h]
  int v25; // [esp+58h] [ebp-2Ch]
  int v26; // [esp+60h] [ebp-24h]
  int v27; // [esp+74h] [ebp-10h]
  int v28; // [esp+78h] [ebp-Ch]
  int v29; // [esp+7Ch] [ebp-8h]

  v23 = 0;
  v9 = (unsigned __int8 *)sub_2CFA0(a1);
  v28 = *((__int16 *)v9 + 36);
  v29 = *((__int16 *)v9 + 37);
  dword_63F78 = 0;
  v15 = sub_25110(a1, a2: 0);
  if ( v15 != -1 )
  {
    v11 = sub_251D0(a1, a2: v15);
    v6 = sub_18B30(a1: v11);
    v16 = *(unsigned __int8 *)(v6 + 11);
    v17 = *(unsigned __int8 *)(v6 + 12);
    v12 = v9[59];
    v13 = *v9;
    v14 = v9[1];
    v3 = sub_18B60(a1: v9[32] + 1);
    v4 = malloc(a1: 100);
    v5 = (_BYTE *)malloc(a1: 6400);
    sub_10B90(a1: a2);
    sub_10DE0(a1: v3, a2: v13, a3: v14, a4: v12);
    sub_118F0(a1, a2);
    v10 = sub_11DA0(a1: v5);
    sub_10B20();
    v7 = malloc(a1: 100);
    for ( i = 0; i < v10; ++i )
    {
      v19 = (unsigned __int8)v5[2 * i];
      v20 = (unsigned __int8)v5[2 * i + 1];
      v21 = sub_11E50(a1: v19, a2: v20, a3: v7, a4: v17, a5: v16, a6: a2 == 0);
      sub_10B20();
      if ( v21 != 0 )
      {
        for ( j = 0; j < v21; ++j )
        {
          v25 = *(unsigned __int8 *)(j + v7);
          v8 = sub_2CFA0(a1: v25);
          v27 = *(__int16 *)(v8 + 72);
          v24 = v28 - *(__int16 *)(v8 + 74);
          if ( v24 <= 2 )
            v26 = 0;
          else
            v26 = 8;
          if ( *(__int16 *)(v8 + 64) < v24 )
          {
            v24 *= 2;
            v26 = 18;
          }
          if ( sub_125C0(a1: v25, a2: v19, a3: v20) == 1 )
            v24 += v29 - v27;
          if ( *(_BYTE *)(v8 + 8) == 0 )
            v24 = 3 * v24 / 2;
          if ( v26 > dword_63F78 || v26 == dword_63F78 && v24 > v23 )
          {
            v23 = v24;
            dword_63F80 = v19;
            dword_63F84 = v20;
            dword_63F74 = v25;
            dword_63F78 = v26;
          }
        }
      }
    }
    free(a1: v7);
    free(a1: v4);
    free(a1: v5);
  }
  return 0;
}
