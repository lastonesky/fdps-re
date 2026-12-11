// sub_41A40  @0x41A40-0x41AC2
// Hex-Rays decompilation, verbatim.
int __usercall sub_41A40@<eax>(int a1@<eax>, int a2, int a3, int a4)
{
  int v4; // edx
  int result; // eax

  v4 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v4 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_set_sequence_user_data(0x%X,%u,%d)\n", a2, a3, a4);
  result = sub_4A930(a1: a2, a2: a3, a3: a4);
  --dword_69E6C;
  return result;
}
