// sub_13C20  @0x13C20-0x13C88
// Hex-Rays decompilation, verbatim.
int __cdecl sub_13C20(int a1, int a2, int a3, int a4)
{
  int i; // [esp+0h] [ebp-10h]
  int v6; // [esp+4h] [ebp-Ch]

  v6 = 0;
  for ( i = 0; i < a1; ++i )
  {
    if ( *(_BYTE *)(a3 + sub_2CFA0(a1: *(unsigned __int8 *)(i + a2))) == 0 )
      v6 += a4;
  }
  return v6;
}
