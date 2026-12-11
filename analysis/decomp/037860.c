// sub_37860  @0x37860-0x378DA
// Hex-Rays decompilation, verbatim.
int sub_37860()
{
  int result; // eax
  int i; // [esp+18h] [ebp-8h]
  int v2; // [esp+1Ch] [ebp-4h]

  for ( i = 29; ; ++i )
  {
    result = i;
    if ( i > 37 )
      break;
    v2 = sub_2CFA0(a1: i);
    *(_BYTE *)(v2 + 52) &= 0xF0u;
  }
  return result;
}
