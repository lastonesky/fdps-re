// sub_12E50  @0x12E50-0x1303B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_12E50(int a1, int a2)
{
  _BOOL1 v3; // [esp+0h] [ebp-20h]
  _BYTE v4[12]; // [esp+8h] [ebp-18h] BYREF
  int v5; // [esp+14h] [ebp-Ch]
  int v6; // [esp+18h] [ebp-8h]

  dword_69CD0 = 0;
  sub_2D7E0(a1);
  sub_119E0(a1: dword_63F80, a2: dword_63F84, a3: a1, a4: a2);
  dword_69CD0 = 1;
  sub_2D7E0(a1: dword_63F74);
  sub_1C2B0(a1, a2: dword_63F74);
  j___delay(a1: 100);
  dword_69CEC = 0;
  if ( byte_60010 != 0 )
  {
    sub_18D50(a1, a2: dword_63F74);
  }
  else
  {
    dword_69CD0 = 0;
    sub_2BC40();
    dword_69CD0 = 1;
    if ( sub_137E0(a1, a2: dword_63F74) == 1 )
      sub_1C2B0(a1: dword_63F74, a2: a1);
    v5 = sub_1CD90(a1, a2: dword_63F74);
    v3 = sub_1C370(a1, a2: dword_63F74, a3: v5) != 0;
    if ( (v3 & (sub_137E0(a1, a2: dword_63F74) == 1)) != 0 )
    {
      sub_1C2B0(a1, a2: dword_63F74);
      sub_1C2B0(a1: dword_63F74, a2: a1);
      sub_1C370(a1: dword_63F74, a2: a1, a3: v5 + 8);
    }
  }
  v6 = sub_26150(a1: v4);
  sub_1D690();
  sub_1D960(a1: dword_63F74, a2: v6, a3: (int)v4);
  dword_69CEC = 15 * dword_69CEC / 10;
  sub_1DD00(a1: dword_63F74);
  return 1;
}
