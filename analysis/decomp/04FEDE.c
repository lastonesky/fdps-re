// sub_4FEDE  @0x4FEDE-0x4FF29
// Hex-Rays decompilation, verbatim.
int __usercall sub_4FEDE@<eax>(int a1@<ebp>, int a2@<edi>, int a3@<esi>)
{
  int v3; // eax
  __int16 v4; // bx

  v3 = sub_5032F(a1: a3 + a1 + 28, a2: a2 + a1 + 28, a3: a3 + a1 + 28);
  *(_WORD *)(a1 + 8) &= *(_WORD *)((char *)&dword_4E5B4[17] + a2 + 2);
  *(_WORD *)(a1 + 8) |= *(_WORD *)((char *)&dword_4E5B4[19] + a2 + 2);
  v4 = *(_WORD *)((char *)&dword_4E5A8[1] + *(unsigned __int16 *)((char *)dword_4E5A8 + a2 + 2) + 2);
  *(_WORD *)(a1 + 4) &= 0xC7FFu;
  *(_WORD *)(a1 + 4) |= v4;
  return (*(int (__fastcall **)(int))(a1 + 118))(a1: v3);
}
