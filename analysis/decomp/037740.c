// sub_37740  @0x37740-0x377BA
// Hex-Rays decompilation, verbatim.
int sub_37740()
{
  int result; // eax
  int i; // [esp+18h] [ebp-8h]
  int v2; // [esp+1Ch] [ebp-4h]

  for ( i = 9; ; ++i )
  {
    result = i;
    if ( i > 44 )
      break;
    v2 = sub_2CFA0(a1: i);
    *(_BYTE *)(v2 + 52) &= 0xF0u;
  }
  return result;
}
