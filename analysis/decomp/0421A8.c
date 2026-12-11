// access  @0x421A8-0x421E6
// Hex-Rays decompilation, verbatim.
int __cdecl access(int a1, char a2)
{
  char v2; // cl
  unsigned __int16 v3; // ax
  char v4; // cf
  unsigned int v5; // ecx

  v3 = 17152;
  __asm { int     21h; DOS - 2+ - GET FILE ATTRIBUTES }
  v4 = 0;
  if ( (a2 & 2) != 0 )
  {
    v4 = 0;
    if ( (v2 & 1) != 0 )
    {
      v3 = 1536;
      v4 = 1;
    }
  }
  v5 = -v4;
  LOWORD(v5) = v3;
  return dosret0(a1: v3, a2: HIWORD(v5));
}
