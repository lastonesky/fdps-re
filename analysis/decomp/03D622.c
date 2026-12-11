// sub_3D622  @0x3D622-0x3D6BA
// Hex-Rays decompilation, verbatim.
int sub_3D622()
{
  int v0; // edx
  int result; // eax

  v0 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v0 == 1 || dword_69E84 != 0) && ((int (*)(void))sub_44CB2)() == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_shutdown()\n");
  result = sub_45869();
  if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) )
  {
    result = sub_44CB2(a1: result);
    if ( result == 0 )
      result = fclose(a1: dword_69E7C);
  }
  --dword_69E6C;
  return result;
}
