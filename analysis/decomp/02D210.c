// sub_2D210  @0x2D210-0x2D317
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2D210(int a1)
{
  unsigned __int8 *v1; // eax
  int v2; // eax
  unsigned __int8 *v4; // [esp+0h] [ebp-Ch]
  int v5; // [esp+4h] [ebp-8h]
  int i; // [esp+8h] [ebp-4h]

  v4 = (unsigned __int8 *)(80 * a1 + dword_69CD8);
  v5 = 24 * v4[1];
  v1 = v4;
  v4[3] = 2;
  for ( i = 1; i < 7; ++i )
  {
    LOBYTE(v1) = i;
    v4[4] = i;
    if ( v5 - dword_69CE0 < 48 && dword_69CE0 >= 4 )
      dword_69CE0 -= 4;
    dword_69CCC -= 4;
    v2 = *(unsigned __int8 *)sub_56509(a1: v1);
    if ( v2 != 2 && *(_BYTE *)sub_56509(a1: v2) != 3 )
      sub_2BC40();
    v1 = (unsigned __int8 *)i;
  }
  if ( *(_BYTE *)sub_56509(a1: v1) == 2 )
    sub_2BC40();
  --v4[1];
  v4[4] = 0;
  return sub_2DDC0(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: 0);
}
