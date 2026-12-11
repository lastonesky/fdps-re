// sub_4F53C  @0x4F53C-0x4F54E
// Hex-Rays decompilation, verbatim.
char __usercall sub_4F53C@<al>(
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
  __int16 v18; // dx
  int v20; // eax

  v20 = sub_50296(a1: edi0 + ebp0 + 28, a2: esi0 + ebp0 + 28);
  v18 = *(_WORD *)(ebp0 + 4) & 0xB8FF;
  HIBYTE(v18) |= *((_BYTE *)&dword_4E5B4[37] + v20 + 3);
  *(_WORD *)(ebp0 + 4) = v18;
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
