// sub_37D90  @0x37D90-0x37E75
// Hex-Rays decompilation, verbatim.
int sub_37D90()
{
  int result; // eax
  int v1; // [esp+0h] [ebp-40h]
  int j; // [esp+4h] [ebp-3Ch]
  int i; // [esp+38h] [ebp-8h]
  int v4; // [esp+3Ch] [ebp-4h]

  if ( dword_69CE8 == 5 )
  {
    for ( i = 25; ; ++i )
    {
      result = i;
      if ( i > 34 )
        break;
      v4 = sub_2CFA0(a1: i);
      *(_BYTE *)(v4 + 52) &= 0xF0u;
    }
  }
  else
  {
    for ( j = 10; ; ++j )
    {
      result = j;
      if ( j > 25 )
        break;
      v1 = sub_2CFA0(a1: j);
      *(_BYTE *)(v1 + 52) &= 0xF0u;
    }
  }
  return result;
}
