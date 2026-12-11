// sub_3D37A  @0x3D37A-0x3D3E6
// Hex-Rays decompilation, verbatim.
int sub_3D37A()
{
  int result; // eax

  if ( (dword_69E64 != 99 || dword_69E74 != 59 || dword_69E70 != 59 || dword_69E64 != dword_69E78)
    && ++dword_69E78 == 100 )
  {
    result = 0;
    dword_69E78 = 0;
    if ( ++dword_69E70 == 60 )
    {
      dword_69E70 = 0;
      if ( ++dword_69E74 == 60 )
      {
        dword_69E74 = 0;
        ++dword_69E64;
      }
    }
  }
  return result;
}
