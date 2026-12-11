// sub_27810  @0x27810-0x278AB
// Hex-Rays decompilation, verbatim.
int __cdecl sub_27810(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-18h]
  int j; // [esp+4h] [ebp-14h]
  int v5; // [esp+8h] [ebp-10h]
  int i; // [esp+Ch] [ebp-Ch]
  int v7; // [esp+10h] [ebp-8h]

  v5 = 0;
  v3 = sub_2CFA0(a1);
  for ( i = 0; i < 5; ++i )
  {
    v7 = *(unsigned __int8 *)(i + v3 + 26);
    for ( j = 0; j < 8; ++j )
    {
      if ( ((v7 >> j) & 1) != 0 )
      {
        if ( a2 != 0 )
          *(_BYTE *)(v5 + a2) = j + 8 * i;
        ++v5;
      }
    }
  }
  return v5;
}
