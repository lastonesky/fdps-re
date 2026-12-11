// sub_4F289  @0x4F289-0x4F2B4
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F289@<al>(
        _WORD *ebp0@<ebp>,
        int edi0@<edi>,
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
  _DWORD *v19; // edi
  int i; // ecx
  _DWORD *v21; // edi

  qmemcpy(esi0, ebp0, 28);
  v19 = esi0 + 7;
  for ( i = 8; i != 0; --i )
  {
    *v19 = *(_DWORD *)((char *)ebp0 + edi0 + 28);
    v21 = v19 + 1;
    *v21++ = *(_DWORD *)((char *)ebp0 + edi0 + 32);
    *(_WORD *)v21 = *(_WORD *)((char *)ebp0 + edi0 + 36);
    v19 = (_DWORD *)((char *)v21 + 2);
    edi0 = *(unsigned __int16 *)((char *)dword_4E5A8 + edi0 + 2);
  }
  *ebp0 = 831;
  ebp0[2] = 0;
  ebp0[4] = -1;
  *(_DWORD *)(ebp0 + 59) = sub_4E9AC;
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
