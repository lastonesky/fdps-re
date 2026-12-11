// sub_44AEB  @0x44AEB-0x44B30
// Hex-Rays decompilation, verbatim.
int __cdecl sub_44AEB(int a1)
{
  int result; // eax

  if ( a1 != -1 && a1 == dword_605FC )
  {
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    dword_605FC = -1;
    return 517;
  }
  return result;
}
