// sub_28590  @0x28590-0x285DF
// Hex-Rays decompilation, verbatim.
int __cdecl sub_28590(int a1, int a2)
{
  int result; // eax
  int v3; // [esp+4h] [ebp-8h]

  v3 = sub_18BC0(a1: a2);
  result = sub_2CFA0(a1);
  *(_WORD *)(result + 68) -= *(unsigned __int8 *)(v3 + 5);
  return result;
}
