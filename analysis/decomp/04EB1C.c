// sub_4EB1C  @0x4EB1C-0x4EB4E
// Hex-Rays decompilation, verbatim.
char __usercall sub_4EB1C@<al>(
        int ebp0@<ebp>,
        int edi0@<edi>,
        int a1,
        __int16 a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        int a13,
        int a14,
        __int16 a15)
{
  _QWORD *v17; // ebx
  int v18; // edx
  _BOOL1 v19; // cf

  v17 = (_QWORD *)(edi0 + ebp0 + 28);
  v18 = -2048;
  if ( (*(_DWORD *)v17 & 0x400) != 0 )
  {
    if ( *(_DWORD *)v17 << 22 == 0 )
      v18 = -4096;
    v19 = __CFADD__(*v17, 2048);
    *v17 += 2048LL;
    if ( v19 )
    {
      *(_DWORD *)(edi0 + ebp0 + 32) = 0x80000000;
      ++*(_WORD *)(edi0 + ebp0 + 36);
    }
  }
  *(_DWORD *)v17 &= v18;
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
