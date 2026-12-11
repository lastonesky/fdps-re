// sub_4A3B0  @0x4A3B0-0x4A3D1
// Hex-Rays decompilation, verbatim.
void __usercall sub_4A3B0(int a1@<eax>, int a2)
{
  if ( a2 != 0 && *(_DWORD *)(a2 + 4) != 1 )
  {
    sub_406A5(a1, a2);
    *(_DWORD *)(a2 + 4) = 2;
  }
}
