// sub_401BC  @0x401BC-0x40293
// Hex-Rays decompilation, verbatim.
void __fastcall sub_401BC(int a1)
{
  int v1; // edx
  int v3; // eax
  unsigned int i; // ebx
  unsigned int j; // ebx

  v1 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v1 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_install_MDI_INI()\n");
  v3 = sub_49CD0();
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v3) == 0 )
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( j = 1; j < dword_69E6C; ++j )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    JUMPOUT(0x3E89F);
  }
  JUMPOUT(0x3E8B4);
}
