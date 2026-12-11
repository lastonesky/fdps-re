// check_order  @0x5227F-0x522BB
// Hex-Rays decompilation, verbatim.
bool __cdecl check_order(_DWORD *a1, _DWORD *a2, int a3)
{
  int v3; // esi

  v3 = calc_yday(a1, a2: a3);
  return v3 > calc_yday(a1: a2, a2: a3);
}
