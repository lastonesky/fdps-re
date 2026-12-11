// sub_27150  @0x27150-0x274AF
// Hex-Rays decompilation, verbatim.
int __cdecl sub_27150(int a1, int a2)
{
  int v3; // [esp+8h] [ebp-58h]
  unsigned __int8 v4[32]; // [esp+18h] [ebp-48h] BYREF
  _BYTE *v5; // [esp+38h] [ebp-28h]
  int i; // [esp+3Ch] [ebp-24h]
  unsigned __int8 *v7; // [esp+40h] [ebp-20h]
  int v8; // [esp+44h] [ebp-1Ch]
  int v9; // [esp+48h] [ebp-18h]
  int v10; // [esp+4Ch] [ebp-14h]
  int v11; // [esp+50h] [ebp-10h]
  int v12; // [esp+54h] [ebp-Ch]
  unsigned __int8 v13; // [esp+5Ch] [ebp-4h]

  v7 = (unsigned __int8 *)sub_2CFA0(a1);
  v3 = dword_63F7C;
  v10 = *(unsigned __int8 *)(2 * v3 + sub_2CFA0(a1) + 11);
  v5 = (_BYTE *)sub_18B30(a1: v10);
  if ( a2 != 0 )
    v9 = (unsigned __int8)v5[17];
  else
    v9 = v5[17] == 0;
  sub_2D7E0(a1);
  v13 = v5[16];
  if ( v13 <= 0xFu )
    v8 = sub_11E50(a1: dword_63F98, a2: dword_63F94, a3: (int)v4, a4: (unsigned __int8)v5[18], a5: 0, a6: v9);
  else
    v8 = sub_13670(a1: dword_63F98, a2: dword_63F94, a3: (int)v4, a4: *v7, a5: v7[1], a6: v13 - 16, a7: v9);
  sub_10B20();
  j___delay(a1: 200);
  dword_69CD0 = (unsigned __int8)v5[18] + 2;
  if ( v13 >= 0x10u )
  {
    sub_1C2B0(a1, a2: v4[0]);
    j___delay(a1: 200);
    for ( i = 64; i >= 0; --i )
    {
      sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: i, a5: i, a6: i);
      j___delay(a1: 4);
    }
    v13 -= 16;
    dword_69CD0 = 6;
    v11 = *(__int16 *)dword_69CB0[0];
    v12 = *(__int16 *)(dword_69CB0[0] + 2);
    dword_63F98 = (dword_63F98 - dword_69CD4 / 24) * v13 + dword_69CD4 / 24;
    dword_63F94 = v13 * (dword_63F94 - dword_69CCC / 24) + dword_69CCC / 24;
    if ( dword_63F98 < v11 )
    {
      if ( dword_63F98 < 0 )
        dword_63F98 = 0;
    }
    else
    {
      dword_63F98 = v11 - 1;
    }
    if ( dword_63F94 < v12 )
    {
      if ( dword_63F94 < 0 )
        dword_63F94 = 0;
    }
    else
    {
      dword_63F94 = v12 - 1;
    }
    dword_6015C = 20;
    sub_2D550(a1: 24 * dword_63F98, a2: 24 * dword_63F94);
    dword_69CD0 = 0;
    for ( i = 1; i < 9; ++i )
      sub_2BC40();
    sub_10B20();
    sub_2D7E0(a1: v4[0]);
  }
  else
  {
    sub_2D550(a1: 24 * dword_63F98, a2: 24 * dword_63F94);
  }
  sub_26270(a1, a2: dword_63F7C, a3: v8, a4: v4);
  dword_69CEC = 0;
  return 0;
}
