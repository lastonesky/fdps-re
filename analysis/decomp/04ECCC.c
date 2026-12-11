// sub_4ECCC  @0x4ECCC-0x4ED04
// Hex-Rays decompilation, verbatim.
void __usercall sub_4ECCC(unsigned __int8 a1@<ah>, int a2@<ebx>, _BYTE *a3@<esi>)
{
  LOWORD(a2) = (a1 >> 3) & 0x18 | *a3 & 7;
  funcs_4ECDF[a2]();
}
