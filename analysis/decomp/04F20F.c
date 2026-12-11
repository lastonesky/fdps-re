// sub_4F20F  @0x4F20F-0x4F22D
// Hex-Rays decompilation, verbatim.
void __usercall sub_4F20F(int a1@<ebp>, int a2@<edi>, int a3@<esi>)
{
  *(_DWORD *)a3 = *(_DWORD *)(a2 + a1 + 28);
  *(_DWORD *)(a3 + 4) = *(_DWORD *)(a2 + a1 + 32);
  *(_WORD *)(a3 + 8) = *(_WORD *)(a2 + a1 + 36);
  JUMPOUT(0x4EB65);
}
