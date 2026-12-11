// sub_31470  @0x31470-0x314E5
// Hex-Rays decompilation, verbatim.
int __cdecl sub_31470(int a1, int a2)
{
  int i; // [esp+0h] [ebp-10h]
  int v4; // [esp+4h] [ebp-Ch]
  int v5; // [esp+8h] [ebp-8h]

  v4 = 0;
  for ( i = 0; i < 12; ++i )
  {
    v5 = *(unsigned __int8 *)(i + 12 * a1 + dword_69D80);
    if ( v5 != 255 )
      *(_DWORD *)(4 * v4++ + a2) = v5;
  }
  return v4;
}
