// sub_3EF4F  @0x3EF4F-0x3EFBC
// Hex-Rays decompilation, verbatim.
void __usercall sub_3EF4F(int a1@<eax>, int a2)
{
  int v2; // edx

  v2 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v2 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_stop_sample(0x%X)\n", a2);
  sub_471E0(a1: a2);
  JUMPOUT(0x3DA14);
}
