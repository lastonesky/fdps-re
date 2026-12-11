// sub_26200  @0x26200-0x2626C
// Hex-Rays decompilation, verbatim.
void __cdecl sub_26200(int a1, int a2, int a3)
{
  int i; // [esp+0h] [ebp-8h]
  int v4; // [esp+4h] [ebp-4h]

  for ( i = 0; i < a1; ++i )
  {
    v4 = sub_28430(a1: *(unsigned __int8 *)(i + a2), a2: a3);
    sub_1F4E0(a1: v4, a2: 0, a3: *(unsigned __int8 *)(i + a2));
  }
  sub_1F310();
}
