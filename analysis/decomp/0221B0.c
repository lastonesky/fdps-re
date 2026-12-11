// sub_221B0  @0x221B0-0x22284
// Hex-Rays decompilation, verbatim.
int __cdecl sub_221B0(int a1, int a2)
{
  int j; // [esp+0h] [ebp-18h]
  int k; // [esp+0h] [ebp-18h]
  int v5; // [esp+4h] [ebp-14h]
  int i; // [esp+8h] [ebp-10h]
  int v7; // [esp+30h] [ebp+18h]

  v5 = *(unsigned __int8 *)(a2 + a1 + 1);
  v7 = a2 + 2;
  dword_69CD0 = 0;
  byte_60159 = 0;
  for ( i = 1; i < 8; ++i )
  {
    for ( j = 0; j < v5; ++j )
      *(_BYTE *)(sub_2CFA0(a1: *(unsigned __int8 *)(j + v7 + a1)) + 5) = i & 1;
    for ( k = 0; k < 3; ++k )
      sub_2BC40();
  }
  dword_69CD0 = 1;
  byte_60159 = 1;
  return v5 + v7;
}
