// sub_448D5  @0x448D5-0x44AEB
// Hex-Rays decompilation, verbatim.
// write access to const memory has been detected, the output may be wrong!
int __cdecl sub_448D5(int a1, int a2, __int16 a3)
{
  int result; // eax

  if ( dword_605FC == -1 )
  {
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { lar     ecx, edx }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { lar     ecx, edx }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { lar     ecx, edx }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    __asm { lar     ecx, edx }
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    dword_4489C = (int)&unk_60608 - ((unsigned int)&unk_60608 & 0xFFFFFFF0) + 512;
    word_44896 = 0;
    word_44887 = 0;
    word_448BC = 0;
    word_448C3 = a3;
    word_448B2 = (unsigned __int16)&dword_44880 - ((unsigned int)&dword_44880 & 0xFFFFFFF0) + 74;
    dword_605FC = a1;
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    dword_60600 = 49407;
    dword_60604 = __DS__;
    __asm { int     31h; DPMI Services   ax=func xxxxh }
    return 517;
  }
  return result;
}
