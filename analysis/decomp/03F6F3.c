// sub_3F6F3  @0x3F6F3-0x3F7EC
// Hex-Rays decompilation, verbatim.
void __usercall sub_3F6F3(int a1@<eax>, int a2, int a3, int a4)
{
  int v4; // edx
  int v6; // eax
  unsigned int i; // ebx
  unsigned int j; // ebx

  v4 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v4 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_install_DIG_driver_image(0x%X,%u,0x%X)\n", a2, a3, a4);
  v6 = sub_46DF0(a1: a2, a2: a3, a3: a4);
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v6) == 0 )
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( j = 1; j < dword_69E6C; ++j )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    JUMPOUT(0x3EBF3);
  }
  JUMPOUT(0x3E8B4);
}
