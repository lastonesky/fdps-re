// sub_3D922  @0x3D922-0x3D99F
// Hex-Rays decompilation, verbatim.
void __fastcall sub_3D922(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v7; // edx

  v7 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v7 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_set_USE16_ISR(%d,0x%X,%u)\n", a5, a6, a7);
  sub_448D5(a1: a5, a2: a6, a3: a7);
  JUMPOUT(0x3D99F);
}
