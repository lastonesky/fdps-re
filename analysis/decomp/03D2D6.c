// sub_3D2D6  @0x3D2D6-0x3D37A
// Hex-Rays decompilation, verbatim.
bool sub_3D2D6()
{
  bool result; // eax

  if ( dword_60398 == 0 )
  {
    sub_3C871(a1: (unsigned int)sub_3D2D6, a2: (unsigned int)sub_4216D);
    sub_3C903(a1: (unsigned int)&dword_69E80, a2: 4);
    sub_3C903(a1: (unsigned int)&dword_69E84, a2: 4);
    sub_3C903(a1: (unsigned int)&dword_69E7C, a2: 4);
    sub_3C903(a1: (unsigned int)&dword_69E64, a2: 4);
    sub_3C903(a1: (unsigned int)&dword_69E74, a2: 4);
    sub_3C903(a1: (unsigned int)&dword_69E70, a2: 4);
    sub_3C903(a1: (unsigned int)&dword_69E78, a2: 4);
    result = sub_3C903(a1: (unsigned int)&dword_69E68, a2: 4);
    dword_60398 = 1;
  }
  return result;
}
