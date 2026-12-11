// sub_3E7D5  @0x3E7D5-0x3E8C0
// Hex-Rays decompilation, verbatim.
int __fastcall sub_3E7D5(int a1)
{
  int v1; // edx
  int v3; // eax
  int v4; // esi
  unsigned int i; // ebx
  unsigned int j; // ebx

  v1 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v1 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_install_DIG_INI()\n");
  v3 = sub_46E30();
  v4 = v3;
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v3) == 0 )
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( j = 1; j < dword_69E6C; ++j )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    fprintf(a1: dword_69E7C, a2: "Result = 0x%X\n", v4);
  }
  --dword_69E6C;
  return v4;
}
