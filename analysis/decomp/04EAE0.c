// sub_4EAE0  @0x4EAE0-0x4EB1C
// Hex-Rays decompilation, verbatim.
char __usercall sub_4EAE0@<al>(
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
  _DWORD *v17; // ebx
  int v18; // edx
  int v19; // eax
  _BOOL1 v20; // cf
  int v21; // eax

  v17 = (_DWORD *)(edi0 + ebp0 + 28);
  v18 = -256;
  v19 = *(_DWORD *)(edi0 + ebp0 + 32);
  v20 = __CFSHL__(v19, 25);
  v21 = v19 << 25;
  if ( v20 )
  {
    if ( v21 == 0 && *v17 == 0 )
      v18 = -512;
    v20 = __CFADD__(*(_DWORD *)(edi0 + ebp0 + 32), 256);
    *(_DWORD *)(edi0 + ebp0 + 32) += 256;
    if ( v20 )
    {
      *(_DWORD *)(edi0 + ebp0 + 32) = 0x80000000;
      ++*(_WORD *)(edi0 + ebp0 + 36);
    }
  }
  *(_DWORD *)(edi0 + ebp0 + 32) &= v18;
  *v17 = 0;
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
