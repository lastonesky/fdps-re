// sub_4FCB2  @0x4FCB2-0x4FCDE
// Hex-Rays decompilation, verbatim.
void __usercall sub_4FCB2(int a1@<ebp>, int a2@<edi>, int a3@<esi>)
{
  *(_DWORD *)(a3 + a1 + 28) = *(_DWORD *)(a2 + a1 + 28);
  *(_DWORD *)(a3 + a1 + 32) = *(_DWORD *)(a2 + a1 + 32);
  *(_WORD *)(a3 + a1 + 36) = *(_WORD *)(a2 + a1 + 36);
  *(_WORD *)(a1 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + a3 + 2);
  JUMPOUT(0x4EB65);
}
