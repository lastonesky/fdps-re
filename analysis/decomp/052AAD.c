// sub_52AAD  @0x52AAD-0x52AC1
// Hex-Rays decompilation, verbatim.
int __usercall sub_52AAD@<eax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int v3; // eax
  int result; // eax

  do
  {
    v3 = *a3++;
    result = v3 ^ 0x8000;
    *a2++ = result;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
