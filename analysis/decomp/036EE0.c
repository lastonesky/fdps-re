// sub_36EE0  @0x36EE0-0x36FB1
// Hex-Rays decompilation, verbatim.
int sub_36EE0()
{
  int result; // eax
  int j; // [esp+18h] [ebp-8h]
  int v2; // [esp+1Ch] [ebp-4h]
  int i; // [esp+34h] [ebp+14h]

  sub_23800(a1: dword_69CF4, a2: 2, a3: 0);
  sub_2D7E0(a1: 30);
  for ( i = 0; i < 12; ++i )
    sub_2BC40();
  sub_1FF30(a1: dword_60124, a2: 13, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  for ( j = 4; ; ++j )
  {
    result = j;
    if ( j > 34 )
      break;
    v2 = sub_2CFA0(a1: j);
    *(_BYTE *)(v2 + 52) &= 0xF0u;
  }
  return result;
}
