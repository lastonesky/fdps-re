// sub_403ED  @0x403ED-0x404D2
// Hex-Rays decompilation, verbatim.
void __usercall sub_403ED(int a1@<eax>, int a2)
{
  int v2; // edx
  int v4; // eax
  unsigned int i; // ebx
  unsigned int j; // ebx

  v2 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v2 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_allocate_sequence_handle(0x%X)\n", a2);
  v4 = sub_49DC0(a1: a2);
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v4) == 0 )
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( j = 1; j < dword_69E6C; ++j )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    JUMPOUT(0x3D89E);
  }
  JUMPOUT(0x3E8B4);
}
