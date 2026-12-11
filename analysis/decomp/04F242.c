// sub_4F242  @0x4F242-0x4F289
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F242@<al>(
        _DWORD *ebp0@<ebp>,
        _DWORD *esi0@<esi>,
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
  _DWORD *v17; // esi
  unsigned int v18; // ebx
  int i; // ecx
  _DWORD *v20; // esi

  qmemcpy(ebp0, esi0, 28);
  v17 = esi0 + 7;
  v18 = 10 * ((ebp0[1] & 0x3800u) >> 11);
  for ( i = 8; i != 0; --i )
  {
    *(_DWORD *)((char *)ebp0 + v18 + 28) = *v17;
    v20 = v17 + 1;
    *(_DWORD *)((char *)ebp0 + v18 + 32) = *v20++;
    *(_WORD *)((char *)ebp0 + v18 + 36) = *(_WORD *)v20;
    v17 = (_DWORD *)((char *)v20 + 2);
    v18 = *(unsigned __int16 *)((char *)dword_4E5A8 + v18 + 2);
  }
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
