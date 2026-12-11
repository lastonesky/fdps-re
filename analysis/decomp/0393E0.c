// sub_393E0  @0x393E0-0x394D6
// Hex-Rays decompilation, verbatim.
int __cdecl sub_393E0(int a1)
{
  int result; // eax
  int v2; // [esp+0h] [ebp-44h]
  int j; // [esp+4h] [ebp-40h]
  int i; // [esp+38h] [ebp-Ch]
  int v5; // [esp+3Ch] [ebp-8h]

  result = *(unsigned __int8 *)(sub_2CFA0(a1) + 6);
  if ( result == 2 )
  {
    for ( i = 12; i <= 89; ++i )
    {
      v5 = sub_2CFA0(a1: i);
      *(_BYTE *)(v5 + 52) &= 0xF0u;
    }
    for ( j = 90; ; ++j )
    {
      result = j;
      if ( j > 91 )
        break;
      v2 = sub_2CFA0(a1: j);
      *(_BYTE *)(v2 + 52) = *(_BYTE *)(v2 + 52) & 0xF0 | 0xA;
    }
  }
  return result;
}
