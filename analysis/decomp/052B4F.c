// sub_52B4F  @0x52B4F-0x52B65
// Hex-Rays decompilation, verbatim.
int __usercall sub_52B4F@<eax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int result; // eax
  int v4; // edx

  do
  {
    result = *a3;
    v4 = a3[1];
    a3 += 2;
    *a2 = v4;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
