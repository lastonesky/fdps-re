// sub_2D0F0  @0x2D0F0-0x2D20E
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2D0F0(int a1)
{
  unsigned __int8 *v1; // eax
  unsigned __int8 *v3; // [esp+0h] [ebp-10h]
  int v4; // [esp+4h] [ebp-Ch]
  int i; // [esp+8h] [ebp-8h]
  int v6; // [esp+Ch] [ebp-4h]

  v3 = (unsigned __int8 *)(80 * a1 + dword_69CD8);
  v6 = 24 * *(__int16 *)(dword_69CB0[0] + 9);
  v4 = 24 * v3[1];
  v1 = v3;
  v3[3] = 0;
  for ( i = 1; i < 7; ++i )
  {
    v3[4] = i;
    if ( v4 - dword_69CE0 > 120 && v6 - 192 > dword_69CE0 )
      dword_69CE0 += 4;
    dword_69CCC += 4;
    if ( *(_BYTE *)((int (*)(void))sub_56509)() != 2 && *(_BYTE *)((int (*)(void))sub_56509)() != 3 )
      sub_2BC40();
    v1 = (unsigned __int8 *)i;
  }
  if ( *(_BYTE *)sub_56509(a1: v1) == 2 )
    sub_2BC40();
  ++v3[1];
  v3[4] = 0;
  return sub_2DDC0(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: 0);
}
