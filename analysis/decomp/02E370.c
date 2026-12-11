// sub_2E370  @0x2E370-0x2E3CF
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2E370(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int v5; // [esp+0h] [ebp-8h]
  int i; // [esp+4h] [ebp-4h]

  v5 = 320 * a2 + 655360 + a1;
  for ( i = 0; ; ++i )
  {
    result = a4 - 1;
    if ( a4 - 1 <= i )
      break;
    memset(a1: v5, a2: a3, a3: a4 - 1);
    v5 += 320;
  }
  return result;
}
