// sub_3EAFF  @0x3EAFF-0x3EBFE
// Hex-Rays decompilation, verbatim.
void __usercall sub_3EAFF(int a1@<eax>, int a2, int a3, int a4)
{
  int v4; // edx
  int v6; // eax
  unsigned int i; // ebx
  unsigned int j; // ebx

  v4 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v4 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_allocate_file_sample(0x%X,0x%X,%d)\n", a2, a3, a4);
  v6 = sub_47959(a1: a2, a2: a3, a3: a4);
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v6) == 0 )
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( j = 1; j < dword_69E6C; ++j )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    JUMPOUT(0x3E8AC);
  }
  JUMPOUT(0x3E8B4);
}
