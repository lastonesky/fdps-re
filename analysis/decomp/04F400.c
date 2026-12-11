// sub_4F400  @0x4F400-0x4F448
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F400@<al>(
        _WORD *ebp0@<ebp>,
        int edi0@<edi>,
        _WORD *esi0@<esi>,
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
  int v18; // eax
  _DWORD *v19; // ebx
  int v21; // [esp-Ch] [ebp-Ch]
  int v22; // [esp-8h] [ebp-8h]
  int v23; // [esp-4h] [ebp-4h]

  v23 = *(_DWORD *)((char *)ebp0 + edi0 + 28);
  v22 = *(_DWORD *)((char *)ebp0 + edi0 + 32);
  v21 = *(_DWORD *)((char *)ebp0 + edi0 + 34);
  sub_509BF(a1: (char *)ebp0 + edi0 + 28, a2: *ebp0 & 0xC00);
  v18 = sub_5067F(a1: (char *)ebp0 + edi0 + 28);
  if ( (__int16)v18 != v18 )
    LOWORD(v18) = 0x8000;
  *esi0 = v18;
  v19 = (_DWORD *)((char *)ebp0 + edi0 + 28);
  *(_DWORD *)((char *)v19 + 6) = v21;
  v19[1] = v22;
  *v19 = v23;
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
