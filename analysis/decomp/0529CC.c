// sub_529CC  @0x529CC-0x529DD
// Hex-Rays decompilation, verbatim.
int __usercall sub_529CC@<eax>(int a1@<ecx>, _BYTE *a2@<edi>, int *a3@<esi>)
{
  int v3; // eax
  int result; // eax

  do
  {
    v3 = *a3++;
    result = v3 ^ 0x8000;
    *a2++ = BYTE1(result);
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
