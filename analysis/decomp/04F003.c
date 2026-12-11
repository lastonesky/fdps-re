// sub_4F003  @0x4F003-0x4F03F
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F003@<al>(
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
  _DWORD *v18; // ebx
  int v20; // [esp-Ch] [ebp-Ch]
  int v21; // [esp-8h] [ebp-8h]
  int v22; // [esp-4h] [ebp-4h]

  v22 = *(_DWORD *)((char *)ebp0 + edi0 + 28);
  v21 = *(_DWORD *)((char *)ebp0 + edi0 + 32);
  v20 = *(_DWORD *)((char *)ebp0 + edi0 + 34);
  sub_509BF(a1: (char *)ebp0 + edi0 + 28, a2: *ebp0 & 0xC00);
  *esi0 = sub_5067F(a1: (char *)ebp0 + edi0 + 28);
  v18 = (_DWORD *)((char *)ebp0 + edi0 + 28);
  *(_DWORD *)((char *)v18 + 6) = v20;
  v18[1] = v21;
  *v18 = v22;
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
