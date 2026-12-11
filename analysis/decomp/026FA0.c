// sub_26FA0  @0x26FA0-0x27037
// Hex-Rays decompilation, verbatim.
void __cdecl sub_26FA0(int a1, int a2, int a3)
{
  int i; // [esp+0h] [ebp-8h]
  int v4; // [esp+4h] [ebp-4h]

  sub_26DD0(a1, a2, a3: aPosionSaf_0);
  sub_1F8E0(a1, a2, a3: 255);
  for ( i = 0; i < a1; ++i )
  {
    v4 = sub_27040(a1: *(unsigned __int8 *)(i + a2), a2: a3);
    sub_1F4E0(a1: v4, a2: 39, a3: *(unsigned __int8 *)(i + a2));
  }
  sub_1F310();
}
