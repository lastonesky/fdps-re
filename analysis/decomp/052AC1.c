// sub_52AC1  @0x52AC1-0x52AD0
// Hex-Rays decompilation, verbatim.
int __usercall sub_52AC1@<eax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int result; // eax

  do
  {
    result = *a3++;
    *a2++ = result;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
