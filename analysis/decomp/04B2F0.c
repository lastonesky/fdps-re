// sub_4B2F0  @0x4B2F0-0x4B360
// Hex-Rays decompilation, verbatim.
void __cdecl sub_4B2F0(int a1, int a2)
{
  int *v2; // esi
  _DWORD *v3; // edi

  v2 = (int *)(a1 + 4 * a2);
  v3 = (_DWORD *)(a1 + 4 * v2[310]);
  sub_3F10C(a1: v3[197] * v3[165] / 127 * v2[374] / 127, a2: v2[293], a3: v3[197] * v3[165] / 127 * v2[374] / 127);
  sub_3F182(a1: v3[181], a2: v2[293], a3: v3[181]);
}
