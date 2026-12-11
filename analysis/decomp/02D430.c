// sub_2D430  @0x2D430-0x2D54F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2D430(int a1)
{
  unsigned __int8 *v1; // eax
  int v2; // eax
  unsigned __int8 *v4; // [esp+0h] [ebp-10h]
  int v5; // [esp+4h] [ebp-Ch]
  int i; // [esp+8h] [ebp-8h]
  int v7; // [esp+Ch] [ebp-4h]

  v4 = (unsigned __int8 *)(80 * a1 + dword_69CD8);
  v7 = 24 * *(__int16 *)(dword_69CB0[0] + 7);
  v5 = 24 * *v4;
  v1 = v4;
  v4[3] = 3;
  for ( i = 1; i < 7; ++i )
  {
    LOBYTE(v1) = i;
    v4[4] = i;
    if ( v5 - dword_69CE4 > 240 )
    {
      v1 = (unsigned __int8 *)(v7 - 312);
      if ( v7 - 312 > dword_69CE4 )
        dword_69CE4 += 4;
    }
    dword_69CD4 += 4;
    v2 = *(unsigned __int8 *)sub_56509(a1: v1);
    if ( v2 != 2 && *(_BYTE *)sub_56509(a1: v2) != 3 )
      sub_2BC40();
    v1 = (unsigned __int8 *)i;
  }
  if ( *(_BYTE *)sub_56509(a1: v1) == 2 )
    sub_2BC40();
  ++*v4;
  v4[4] = 0;
  return sub_2DDC0(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: 0);
}
