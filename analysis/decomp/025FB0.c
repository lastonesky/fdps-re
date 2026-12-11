// sub_25FB0  @0x25FB0-0x26040
// Hex-Rays decompilation, verbatim.
int __cdecl sub_25FB0(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-18h]
  int v4; // [esp+8h] [ebp-10h]
  int i; // [esp+Ch] [ebp-Ch]
  int v6; // [esp+10h] [ebp-8h]

  v3 = sub_2CFA0(a1);
  v4 = sub_18B90(a1: *(unsigned __int8 *)(v3 + 32));
  v6 = *(unsigned __int8 *)sub_18B30(a1: a2);
  for ( i = 0; ; ++i )
  {
    if ( i >= 6 )
      return 0;
    if ( *(unsigned __int8 *)(i + v4) == v6 )
      break;
  }
  return 1;
}
