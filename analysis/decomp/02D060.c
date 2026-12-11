// sub_2D060  @0x2D060-0x2D0E3
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2D060(int a1, int a2, int a3)
{
  int result; // eax
  int i; // [esp+0h] [ebp-8h]
  int v5; // [esp+4h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= a3 )
      break;
    v5 = *(unsigned __int8 *)(i + a2);
    if ( *(_BYTE *)(i + a2) != 0 )
    {
      if ( v5 == 1 )
      {
        sub_2D320(a1);
      }
      else if ( v5 == 2 )
      {
        sub_2D210(a1);
      }
      else
      {
        sub_2D430(a1);
      }
    }
    else
    {
      sub_2D0F0(a1);
    }
  }
  return result;
}
