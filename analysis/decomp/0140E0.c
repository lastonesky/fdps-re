// sub_140E0  @0x140E0-0x1413F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_140E0(int a1, int a2)
{
  if ( *(unsigned __int16 *)(a1 + 12) > a2 && a2 >= 0 )
    return *(_DWORD *)(4 * a2 + *(_DWORD *)(a1 + 14) + a1) + a1;
  else
    return 0;
}
