// unknown_libname_3  @0x55CD0-0x55CFD
// Hex-Rays decompilation, verbatim.
// Watcom v9-*1.5  32bit DOS runtime
int __cdecl unknown_libname_3(int a1, int a2, int a3)
{
  int v3; // eax
  int v4; // eax

  v3 = a1;
  __asm { int     21h; DOS - SET DISK TRANSFER AREA ADDRESS }
  BYTE1(v3) = 78;
  __asm { int     21h; DOS - 2+ - FIND FIRST ASCIZ (FINDFIRST) }
  v4 = _doserror(a1: v3, a2: a1);
  return sub_55D20(a1: v4, a2: a3);
}
