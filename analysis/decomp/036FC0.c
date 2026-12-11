// sub_36FC0  @0x36FC0-0x3703A
// Hex-Rays decompilation, verbatim.
int sub_36FC0()
{
  int result; // eax
  int i; // [esp+18h] [ebp-8h]
  int v2; // [esp+1Ch] [ebp-4h]

  for ( i = 4; ; ++i )
  {
    result = i;
    if ( i > 8 )
      break;
    v2 = sub_2CFA0(a1: i);
    *(_BYTE *)(v2 + 52) &= 0xF0u;
  }
  return result;
}
