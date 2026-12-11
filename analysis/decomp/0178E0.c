// sub_178E0  @0x178E0-0x1797D
// Hex-Rays decompilation, verbatim.
int sub_178E0()
{
  int v0; // eax
  int v2; // [esp+0h] [ebp-8h]

  v2 = *(unsigned __int8 *)sub_56509();
  if ( v2 == dword_63FC4 )
  {
    v0 = dword_63FC8;
    if ( dword_63FC8 == dword_69D64 )
    {
      v2 = 255;
    }
    else
    {
      if ( ++dword_60018 < 5 || dword_60018 % 3 != 0 )
        v2 = 255;
      v0 = dword_69D64;
      dword_63FC8 = dword_69D64;
    }
  }
  else
  {
    dword_60018 = 0;
    v0 = v2;
    dword_63FC4 = v2;
  }
  sub_56523(a1: v0);
  return v2;
}
