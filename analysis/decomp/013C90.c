// sub_13C90  @0x13C90-0x13E0A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_13C90(int a1, int a2)
{
  int v2; // eax
  unsigned __int8 v4[32]; // [esp+0h] [ebp-40h] BYREF
  _BYTE v5[12]; // [esp+20h] [ebp-20h] BYREF
  int v6; // [esp+2Ch] [ebp-14h]
  int v7; // [esp+30h] [ebp-10h]
  int v8; // [esp+34h] [ebp-Ch]
  int v9; // [esp+38h] [ebp-8h]

  v8 = sub_18BC0(a1: dword_63F90);
  if ( a2 != 0 )
    v9 = *(unsigned __int8 *)(v8 + 6);
  else
    v9 = *(_BYTE *)(v8 + 6) == 0;
  if ( dword_63F88 < 6 )
    return 0;
  sub_2D7E0(a1);
  v6 = sub_11E50(a1: dword_63F9C, a2: dword_63FA0, a3: v4, a4: *(unsigned __int8 *)(v8 + 4), a5: 0, a6: v9);
  sub_10B20();
  dword_69CD0 = *(unsigned __int8 *)(v8 + 4) + 2;
  sub_2D550(a1: 24 * dword_63F9C, a2: 24 * dword_63FA0);
  j___delay(a1: 200);
  dword_69CD0 = 0;
  sub_2BC40();
  if ( byte_60010 == 1 )
    sub_1A4A0(a1, a2: dword_63F90, a3: v6, a4: v4);
  else
    sub_288C0(a1, a2: dword_63F90, a3: v6, a4: v4);
  v7 = sub_274B0(a1: v5);
  v2 = sub_2BC40();
  sub_1D690(a1: v2);
  sub_1D960(a1: dword_63F74, a2: v7, a3: (int)v5);
  dword_69CEC = 0;
  dword_69CD0 = 0;
  return 1;
}
