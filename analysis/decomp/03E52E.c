// sub_3E52E  @0x3E52E-0x3E590
// Hex-Rays decompilation, verbatim.
void __fastcall sub_3E52E(int a1)
{
  int v1; // edx

  v1 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v1 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_release_all_timers()\n");
  sub_44D54();
  JUMPOUT(0x3D6B2);
}
