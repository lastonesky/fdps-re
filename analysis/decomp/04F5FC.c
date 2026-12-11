// sub_4F5FC  @0x4F5FC-0x4F624
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F5FC@<al>(
        int ebp0@<ebp>,
        int edi0@<edi>,
        int esi0@<esi>,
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
  int v18; // ebx
  int v19; // esi
  __int16 v20; // ax

  v18 = edi0 + ebp0 + 28;
  v19 = esi0 + ebp0 + 28;
  *(_DWORD *)v19 = _InterlockedExchange((volatile __int32 *)v18, *(_DWORD *)v19);
  *(_DWORD *)(v19 + 4) = _InterlockedExchange((volatile __int32 *)(edi0 + ebp0 + 32), *(_DWORD *)(v19 + 4));
  v20 = *(_WORD *)(edi0 + ebp0 + 36);
  *(_WORD *)(v18 + 8) = *(_WORD *)(v19 + 8);
  *(_WORD *)(v19 + 8) = v20;
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
