// sub_392C0  @0x392C0-0x39336
// Hex-Rays decompilation, verbatim.
int sub_392C0()
{
  int result; // eax
  int i; // [esp+14h] [ebp+14h]

  sub_23800(a1: dword_69CF4, a2: dword_69CE8 / 2, a3: 0);
  dword_69CD0 = 0;
  result = sub_2D550(a1: 288, a2: 0);
  for ( i = 0; i < 12; ++i )
  {
    sub_2BC40();
    result = i;
  }
  dword_69CD0 = 1;
  return result;
}
