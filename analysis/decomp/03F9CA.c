// sub_3F9CA  @0x3F9CA-0x3FA59
// Hex-Rays decompilation, verbatim.
void __usercall sub_3F9CA(int a1@<eax>, int a2, int a3, int a4, int a5)
{
  int v5; // edx

  v5 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v5 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_load_sample_buffer(0x%X,%u,0x%X,%u)\n", a2, a3, a4, a5);
  sub_473C0(a1: a2, a2: a3, a3: a4, a4: a5);
  JUMPOUT(0x3D9A2);
}
