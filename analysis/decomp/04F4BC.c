// sub_4F4BC  @0x4F4BC-0x4F4E0
// Hex-Rays decompilation, verbatim.
void __usercall sub_4F4BC(_WORD *a1@<ebp>, int a2@<edi>, _DWORD *a3@<esi>)
{
  sub_509BF(a1: (char *)a1 + a2 + 28, a2: *a1 & 0xC00);
  *a3 = ((int (__fastcall *)(char *))loc_50684)(a1: (char *)a1 + a2 + 28);
  JUMPOUT(0x4EB65);
}
