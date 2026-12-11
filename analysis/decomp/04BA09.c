// sub_4BA09  @0x4BA09-0x4BA5D
// Hex-Rays decompilation, verbatim.
void __usercall sub_4BA09(int a1@<eax>, int *a2)
{
  int i; // esi

  for ( i = 0; i < a2[309]; ++i )
    sub_3EBFE(a1: i, a2: a2[i + 293]);
  sub_41866(a1, a2: *a2, a3: a2[3]);
  sub_41953(a1: *a2, a2: *a2, a3: a2[4]);
  sub_3C792(a1: (int)a2, a2: 1628);
  JUMPOUT(0x4B88A);
}
