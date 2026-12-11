// sub_1E340  @0x1E340-0x1E3BA
// Hex-Rays decompilation, verbatim.
_WORD *__cdecl sub_1E340(_WORD *a1, unsigned __int8 *a2, int a3)
{
  int v4; // [esp+0h] [ebp-8h]
  int v5; // [esp+4h] [ebp-4h]

  v4 = *a2;
  v5 = a2[1] - v4;
  if ( v5 != 0 )
    v5 = rand(a1: a2[1] - v4) % v5;
  dword_64038 = v5 + v4;
  sub_17520(a1: a3, a2: 164, a3: v5 + v4, a4: 0, a5: 0);
  *a1 += dword_64038;
  return a1;
}
