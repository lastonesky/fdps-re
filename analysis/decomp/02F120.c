// sub_2F120  @0x2F120-0x2F19F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2F120(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int result; // eax
  int i; // [esp+0h] [ebp-14h]
  int j; // [esp+8h] [ebp-Ch]

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= a6 )
      break;
    for ( j = 0; j < a5; ++j )
    {
      if ( *(_BYTE *)(j + a1) != 0 )
        *(_BYTE *)(j + a3) = *(_BYTE *)(j + a1);
    }
    a1 += a2;
    a3 += a4;
  }
  return result;
}
