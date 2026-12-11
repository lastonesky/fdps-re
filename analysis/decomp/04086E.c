// sub_4086E  @0x4086E-0x408F0
// Hex-Rays decompilation, verbatim.
int __usercall sub_4086E@<eax>(int a1@<eax>, int a2, int a3, int a4)
{
  int v4; // edx
  int result; // eax

  v4 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v4 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_set_sequence_volume(0x%X,%d,%d)\n", a2, a3, a4);
  result = sub_4A460(a1: a2, a2: a3, a3: a4);
  --dword_69E6C;
  return result;
}
