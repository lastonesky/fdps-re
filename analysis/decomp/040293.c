// sub_40293  @0x40293-0x40380
// Hex-Rays decompilation, verbatim.
void __usercall sub_40293(int a1@<eax>, const char *a2, int a3)
{
  int v3; // edx
  int v5; // eax
  unsigned int i; // ebx
  unsigned int j; // ebx

  v3 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v3 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_install_MDI_driver_file(%s,0x%X)\n", a2, a3);
  v5 = sub_49C10(a1: a2, a2: a3);
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v5) == 0 )
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( j = 1; j < dword_69E6C; ++j )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    JUMPOUT(0x3E75D);
  }
  JUMPOUT(0x3E8B4);
}
