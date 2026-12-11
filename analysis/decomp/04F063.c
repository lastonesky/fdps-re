// sub_4F063  @0x4F063-0x4F086
// Hex-Rays decompilation, verbatim.
int __usercall sub_4F063@<eax>(int a1@<ebp>, int a2@<edi>, _DWORD *a3@<esi>)
{
  int v3; // eax

  sub_50734(a1: *a3, a2: a3[1], a3: a1 + 108);
  v3 = sub_500D0(a1: a2 + a1 + 28, a2: a1 + 108, a3: a2 + a1 + 28);
  return (*(int (__fastcall **)(int))(a1 + 118))(a1: v3);
}
