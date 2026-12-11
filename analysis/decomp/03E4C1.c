// sub_3E4C1  @0x3E4C1-0x3E52E
// Hex-Rays decompilation, verbatim.
void __usercall sub_3E4C1(int a1@<eax>, int a2)
{
  int v2; // edx

  v2 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v2 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_release_timer_handle(%u)\n", a2);
  sub_44D2D(a1: a2);
  JUMPOUT(0x3DA14);
}
