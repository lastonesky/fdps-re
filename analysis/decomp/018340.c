// sub_18340  @0x18340-0x183B8
// Hex-Rays decompilation, verbatim.
int __cdecl sub_18340(int a1)
{
  int i; // [esp+0h] [ebp-10h]
  int v3; // [esp+4h] [ebp-Ch]

  v3 = 0;
  for ( i = 0; i < dword_60150; ++i )
  {
    if ( *(unsigned __int8 *)(sub_2CFA0(a1: i) + 6) == a1 && sub_109B0(a1: i) == 0 )
      ++v3;
  }
  return v3;
}
