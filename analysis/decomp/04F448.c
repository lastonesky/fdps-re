// sub_4F448  @0x4F448-0x4F478
// Hex-Rays decompilation, verbatim.
void __usercall sub_4F448(_WORD *a1@<ebp>, int a2@<edi>, _WORD *a3@<esi>)
{
  int v3; // eax

  sub_509BF(a1: (char *)a1 + a2 + 28, a2: *a1 & 0xC00);
  v3 = sub_5067F(a1: (char *)a1 + a2 + 28);
  if ( (__int16)v3 != v3 )
    LOWORD(v3) = 0x8000;
  *a3 = v3;
  JUMPOUT(0x4EB65);
}
