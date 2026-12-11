// sub_39340  @0x39340-0x393D2
// Hex-Rays decompilation, verbatim.
int __cdecl sub_39340(int a1)
{
  int result; // eax
  int i; // [esp+18h] [ebp-Ch]
  int v3; // [esp+1Ch] [ebp-8h]

  result = *(unsigned __int8 *)(sub_2CFA0(a1) + 6);
  if ( result == 2 )
  {
    for ( i = 36; ; ++i )
    {
      result = i;
      if ( i > 89 )
        break;
      v3 = sub_2CFA0(a1: i);
      *(_BYTE *)(v3 + 52) &= 0xF0u;
    }
  }
  return result;
}
