// sub_3DB3B  @0x3DB3B-0x3DBA8
// Hex-Rays decompilation, verbatim.
void __usercall sub_3DB3B(int a1@<eax>, int a2)
{
  int v2; // edx

  v2 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v2 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_delay(%d)\n", a2);
  sub_44C75(a1: a2);
  JUMPOUT(0x3DA14);
}
