// sub_3ECD8  @0x3ECD8-0x3EDD2
// Hex-Rays decompilation, verbatim.
void __fastcall sub_3ECD8(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v7; // edx
  int v9; // eax
  unsigned int i; // ebx
  unsigned int j; // ebx

  v7 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v7 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_set_sample_file(0x%X,0x%X,%d)\n", a5, a6, a7);
  v9 = sub_47A86(a1: a5, a2: a6, a3: a7);
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v9) == 0 )
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( j = 1; j < dword_69E6C; ++j )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    JUMPOUT(0x3EDD2);
  }
  JUMPOUT(0x3E8B4);
}
