// sub_224C0  @0x224C0-0x225C2
// Hex-Rays decompilation, verbatim.
int __cdecl sub_224C0(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-28h]
  int v4; // [esp+4h] [ebp-24h]
  int v5; // [esp+8h] [ebp-20h]
  int i; // [esp+Ch] [ebp-1Ch]
  int v7; // [esp+10h] [ebp-18h]
  int j; // [esp+14h] [ebp-14h]
  unsigned int v9; // [esp+18h] [ebp-10h]
  unsigned int v10; // [esp+1Ch] [ebp-Ch]
  char v11; // [esp+20h] [ebp-8h]
  int v12; // [esp+40h] [ebp+18h]

  v3 = dword_69CE4;
  v4 = dword_69CE0;
  v5 = *(unsigned __int8 *)(a2 + a1 + 1);
  v7 = *(unsigned __int8 *)(a2 + a1 + 2);
  v12 = a2 + 3;
  v11 = byte_60159;
  byte_60159 = 0;
  for ( i = 0; i < v7; ++i )
  {
    v9 = *(unsigned __int8 *)(v12 + a1);
    if ( v9 > 0x7F )
      v9 -= 256;
    v10 = *(unsigned __int8 *)(v12 + a1 + 1);
    if ( v10 > 0x7F )
      v10 -= 256;
    v12 += 2;
    dword_69CE4 = v9 + v3;
    dword_69CE0 = v10 + v4;
    for ( j = 0; j < v5; ++j )
      sub_2BC40();
  }
  dword_69CE4 = v3;
  dword_69CE0 = v4;
  byte_60159 = v11;
  return v12;
}
