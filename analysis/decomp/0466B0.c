// sub_466B0  @0x466B0-0x4675A
// Hex-Rays decompilation, verbatim.
int __usercall sub_466B0@<eax>(int a1@<eax>, int *a2)
{
  int v2; // eax

  if ( a2[21] != 0 )
  {
    sub_3DA33(a1, a2: *a2, a3: 1026, a4: 0, a5: 0);
    a2[21] = 0;
    sub_54567(a1: a2);
    sub_544D5(a1: a2, a2: 0);
    v2 = sub_544D5(a1: a2, a2: 1);
    sub_3DB3B(a1: v2, a2: 10);
  }
  sub_3E4C1(a1, a2: a2[3]);
  sub_3C842(a1: a2[10], a2: a2[8], a3: a2[9]);
  sub_3C792(a1: a2[23], a2: 2196 * a2[24]);
  sub_3C792(a1: a2[20], a2: a2[19]);
  return sub_3C792(a1: (int)a2, a2: 136);
}
