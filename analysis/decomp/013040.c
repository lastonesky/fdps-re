// sub_13040  @0x13040-0x132A6
// Hex-Rays decompilation, verbatim.
int __cdecl sub_13040(int a1, int a2)
{
  _BYTE v3[32]; // [esp+0h] [ebp-70h] BYREF
  _BYTE *v4; // [esp+20h] [ebp-50h]
  int v5; // [esp+24h] [ebp-4Ch]
  unsigned __int8 *v6; // [esp+28h] [ebp-48h]
  _BYTE *v7; // [esp+2Ch] [ebp-44h]
  int v8; // [esp+30h] [ebp-40h]
  int v9; // [esp+34h] [ebp-3Ch]
  int v10; // [esp+38h] [ebp-38h]
  int j; // [esp+3Ch] [ebp-34h]
  int v12; // [esp+40h] [ebp-30h]
  int v13; // [esp+44h] [ebp-2Ch]
  int v14; // [esp+48h] [ebp-28h]
  int v15; // [esp+4Ch] [ebp-24h]
  int v16; // [esp+50h] [ebp-20h]
  int i; // [esp+54h] [ebp-1Ch]
  int v18; // [esp+58h] [ebp-18h]
  int v19; // [esp+5Ch] [ebp-14h]
  int v21; // [esp+64h] [ebp-Ch]
  unsigned __int8 v22; // [esp+68h] [ebp-8h]
  unsigned __int8 v23; // [esp+6Ch] [ebp-4h]

  dword_63F8C = 0;
  v5 = sub_18B60(a1: 0);
  v6 = (unsigned __int8 *)sub_2CFA0(a1);
  v21 = *((__int16 *)v6 + 34);
  v18 = *v6;
  v19 = v6[1];
  v7 = (_BYTE *)malloc(a1: 400);
  v16 = sub_25210(a1);
  if ( v16 == 0 )
    return 0;
  for ( i = 0; i < v16; ++i )
  {
    v9 = v6[2 * i + 11];
    v4 = (_BYTE *)sub_18B30(a1: v9);
    v22 = 0;
    v23 = v4[16];
    if ( v23 > 0xFu )
    {
      v23 = 1;
      v22 = 1;
    }
    if ( v4[13] != 0 )
    {
      sub_11E50(a1: v18, a2: v19, a3: 0, a4: v23, a5: v22, a6: 0);
      v10 = sub_11DA0(a1: v7);
      sub_10B20();
      for ( j = 0; j < v10; ++j )
      {
        v12 = (unsigned __int8)v7[2 * j];
        v13 = (unsigned __int8)v7[2 * j + 1];
        if ( a2 != 0 )
          v14 = (unsigned __int8)v4[17];
        else
          v14 = v4[17] == 0;
        v23 = v4[16];
        if ( v23 <= 0xFu )
          v15 = sub_11E50(a1: v12, a2: v13, a3: (int)v3, a4: (unsigned __int8)v4[18], a5: 0, a6: v14);
        else
          v15 = sub_13670(a1: v12, a2: v13, a3: v3, a4: v18, a5: v19, a6: v23 - 16, a7: v14);
        sub_10B20();
        if ( v15 != 0 )
        {
          v8 = sub_132B0(a1: v9, a2: v15, a3: v3);
          if ( v8 > dword_63F8C )
          {
            dword_63F8C = v8;
            dword_63F98 = v12;
            dword_63F94 = v13;
            dword_63F7C = i;
          }
        }
      }
    }
  }
  free(a1: v7);
  return 0;
}
