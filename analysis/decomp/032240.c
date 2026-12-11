// sub_32240  @0x32240-0x322E0
// Hex-Rays decompilation, verbatim.
int __cdecl sub_32240(int a1, int a2, int a3)
{
  int v4; // [esp+0h] [ebp-10h]
  int i; // [esp+4h] [ebp-Ch]
  int v6; // [esp+8h] [ebp-8h]

  v4 = 299 - 26 * a2;
  for ( i = 0; i < a2; ++i )
  {
    if ( a3 == i )
      v6 = 26;
    else
      v6 = 27;
    sub_15B80(a1: 26 * i + v4 + 689280, a2: 320, a3: v6);
    sub_15B80(a1: 26 * i + v4 + 689280, a2: 320, a3: *(_DWORD *)(a1 + 4 * i));
  }
  return sub_15BD0();
}
