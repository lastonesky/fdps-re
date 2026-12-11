// sub_3D9AC  @0x3D9AC-0x3DA20
// Hex-Rays decompilation, verbatim.
int __usercall sub_3D9AC@<eax>(int a1@<eax>, int a2)
{
  int v2; // edx
  int result; // eax

  v2 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v2 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_restore_USE16_ISR(%d)\n", a2);
  result = sub_44AEB(a1: a2);
  --dword_69E6C;
  return result;
}
