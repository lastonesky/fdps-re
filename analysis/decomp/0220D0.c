// sub_220D0  @0x220D0-0x221A7
// Hex-Rays decompilation, verbatim.
int __cdecl sub_220D0(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-18h]
  int v4; // [esp+4h] [ebp-14h]
  int i; // [esp+Ch] [ebp-Ch]
  int j; // [esp+Ch] [ebp-Ch]
  int v7; // [esp+30h] [ebp+18h]

  dword_69CD0 = 0;
  byte_60159 = 0;
  v3 = *(unsigned __int8 *)(a2 + a1 + 1);
  v4 = *(unsigned __int8 *)(a2 + a1 + 2);
  v7 = a2 + 3;
  for ( i = 0; i < v4; ++i )
    *(_BYTE *)(sub_2CFA0(a1: *(unsigned __int8 *)(v7 + 2 * i + a1)) + 3) = *(_BYTE *)(a1 + v7 + 2 * i + 1);
  for ( j = 0; j < v3; ++j )
    sub_2BC40();
  dword_69CD0 = 1;
  byte_60159 = 1;
  return 2 * v4 + v7;
}
