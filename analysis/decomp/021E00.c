// sub_21E00  @0x21E00-0x21F27
// Hex-Rays decompilation, verbatim.
int __cdecl sub_21E00(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-24h]
  int v4; // [esp+4h] [ebp-20h]
  int i; // [esp+8h] [ebp-1Ch]
  int v6; // [esp+Ch] [ebp-18h]
  int v7; // [esp+10h] [ebp-14h]
  int v8; // [esp+14h] [ebp-10h]
  int v9; // [esp+18h] [ebp-Ch]
  int v10; // [esp+1Ch] [ebp-8h]

  v3 = 24 * *(unsigned __int8 *)(a2 + a1 + 1);
  v4 = 24 * *(unsigned __int8 *)(a2 + a1 + 2);
  v6 = abs(a1: v3 - dword_69CE4);
  v7 = abs(a1: v4 - dword_69CE0);
  if ( v6 <= v7 )
    v8 = v7 / 24;
  else
    v8 = v6 / 24;
  if ( v8 != 0 )
  {
    v9 = (v3 - dword_69CE4) / v8;
    v10 = (v4 - dword_69CE0) / v8;
    for ( i = 0; i < v8; ++i )
    {
      dword_69CE4 += v9;
      dword_69CE0 += v10;
      sub_2BC40();
    }
  }
  dword_69CD4 = v3 + 24;
  dword_69CCC = v4 + 24;
  dword_69CE4 = v3;
  dword_69CE0 = v4;
  return a2 + 3;
}
