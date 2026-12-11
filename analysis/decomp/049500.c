// sub_49500  @0x49500-0x49560
// Hex-Rays decompilation, verbatim.
int __usercall sub_49500@<eax>(int a1@<eax>, int *a2)
{
  int v2; // edi
  int v3; // esi

  v2 = 0;
  if ( a2[7] > 0 )
  {
    v3 = 0;
    do
    {
      ++v2;
      sub_4077F(a1: v3 + a2[6], a2: v3 + a2[6]);
      v3 += 1748;
    }
    while ( v2 < a2[7] );
  }
  sub_3E4C1(a1, a2: a2[3]);
  sub_3C792(a1: a2[6], a2: 1748 * a2[7]);
  return sub_3C792(a1: (int)a2, a2: 464);
}
