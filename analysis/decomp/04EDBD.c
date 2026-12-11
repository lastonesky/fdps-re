// sub_4EDBD  @0x4EDBD-0x4EDDC
// Hex-Rays decompilation, verbatim.
int __usercall sub_4EDBD@<eax>(int a1@<ebp>, int a2@<edi>, _DWORD *a3@<esi>)
{
  int v3; // eax

  sub_508FA(a1: *a3, a2: a1 + 108);
  v3 = sub_5032F(a1: a2 + a1 + 28, a2: a1 + 108, a3: a2 + a1 + 28);
  return (*(int (__fastcall **)(int))(a1 + 118))(a1: v3);
}
