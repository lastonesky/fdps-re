// sub_4EEF6  @0x4EEF6-0x4EF15
// Hex-Rays decompilation, verbatim.
int __usercall sub_4EEF6@<eax>(int a1@<ebp>, int a2@<edi>, _DWORD *a3@<esi>)
{
  int v3; // eax

  sub_506EE(a1: *a3, a2: a1 + 108);
  v3 = sub_50504(a1: a2 + a1 + 28, a2: a1 + 108, a3: a2 + a1 + 28);
  return (*(int (__fastcall **)(int))(a1 + 118))(a1: v3);
}
