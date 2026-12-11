// sub_41421  @0x41421-0x41529
// Hex-Rays decompilation, verbatim.
void __usercall sub_41421(int a1@<eax>, int a2, _DWORD *a3, _DWORD *a4)
{
  int v4; // edx
  int v6; // eax
  unsigned int i; // ebx
  unsigned int j; // ebx

  v4 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v4 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_sequence_position(0x%X,0x%X,0x%X)\n", a2, a3, a4);
  v6 = sub_4A790(a1: a2, a2: a3, a3: a4);
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v6) == 0 )
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( j = 1; j < dword_69E6C; ++j )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    fprintf(a1: dword_69E7C, a2: "Result = %d:%d\n", *a4 + 1, *a3 + 1);
    JUMPOUT(0x3FA51);
  }
  JUMPOUT(0x3D9A2);
}
