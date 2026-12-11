// sub_3D3E6  @0x3D3E6-0x3D488
// Hex-Rays decompilation, verbatim.
int sub_3D3E6()
{
  int v0; // eax
  int v1; // ebp
  int v2; // edi
  int v3; // esi
  unsigned int i; // ebx
  unsigned int j; // ebx
  int v7; // [esp+0h] [ebp-14h]

  v0 = sub_444FC();
  v7 = dword_69E64;
  v1 = dword_69E74;
  v2 = dword_69E70;
  v3 = dword_69E78;
  sub_44509(a1: v0);
  if ( dword_69E6C == 1 )
  {
    fprintf(a1: dword_69E7C, a2: "[%.02u:%.02u:%.02u.%.02u] ", v7, v1, v2, v3);
  }
  else
  {
    for ( i = 0; i < 0xE; ++i )
      fprintf(a1: dword_69E7C, a2: " ");
  }
  for ( j = 1; j < dword_69E6C; ++j )
    fprintf(a1: dword_69E7C, a2: &unk_62279);
  return 1;
}
