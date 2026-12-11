// sub_3C573  @0x3C573-0x3C5CB
// Hex-Rays decompilation, verbatim.
int sub_3C573()
{
  int v0; // ebx

  dword_69DEC = dword_69E01;
  v0 = word_69DFF;
  if ( word_69DFF + 1 <= (unsigned __int8)byte_69E07 )
  {
    sub_3BE38(a1: (__int16)(word_69DFF + 1));
    dword_69DE4 = dword_69E01;
    return sub_3BE38(a1: v0);
  }
  else
  {
    dword_69DE4 = dword_69E0B;
    return dword_69E0B;
  }
}
