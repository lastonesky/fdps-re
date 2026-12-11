// sub_28EB0  @0x28EB0-0x28F34
// Hex-Rays decompilation, verbatim.
int __cdecl sub_28EB0(int a1)
{
  int result; // eax
  int v2; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h]

  result = sub_2CFA0(a1);
  v2 = result;
  for ( i = 0; i < 3; ++i )
  {
    if ( rand(a1: result) % 100 < 20 && sub_29050(a1) == 0 )
      *(_BYTE *)(i + v2 + 37) = rand(a1: 0) % 2 + 2;
    result = i;
  }
  return result;
}
