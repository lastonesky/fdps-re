// sub_34290  @0x34290-0x34303
// Hex-Rays decompilation, verbatim.
int __cdecl sub_34290(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-Ch]
  int i; // [esp+4h] [ebp-8h]

  v3 = sub_25210(a1);
  if ( v3 == 0 )
    return -1;
  for ( i = 0; ; ++i )
  {
    if ( i >= v3 )
      return -1;
    if ( sub_251D0(a1, a2: i) == a2 )
      break;
  }
  return i;
}
