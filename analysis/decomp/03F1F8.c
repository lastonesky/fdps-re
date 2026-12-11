// sub_3F1F8  @0x3F1F8-0x3F26E
// Hex-Rays decompilation, verbatim.
void __usercall sub_3F1F8(int a1@<eax>, int a2, int a3)
{
  int v3; // edx

  v3 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v3 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_set_sample_loop_count(0x%X,%d)\n", a2, a3);
  sub_47150(a1: a2, a2: a3);
  JUMPOUT(0x3D91A);
}
