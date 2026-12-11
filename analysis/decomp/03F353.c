// sub_3F353  @0x3F353-0x3F433
// Hex-Rays decompilation, verbatim.
void __fastcall sub_3F353(int a1, int a2, int a3, int a4, int a5)
{
  int v5; // edx
  int v7; // eax
  unsigned int i; // ebx
  unsigned int j; // ebx

  v5 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v5 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_sample_playback_rate(0x%X)\n", a5);
  v7 = sub_47070(a1: a5);
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v7) == 0 )
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( j = 1; j < dword_69E6C; ++j )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    JUMPOUT(0x3F433);
  }
  JUMPOUT(0x3E8B4);
}
