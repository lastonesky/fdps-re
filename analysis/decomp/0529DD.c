// sub_529DD  @0x529DD-0x529E9
// Hex-Rays decompilation, verbatim.
int __usercall sub_529DD@<eax>(int a1@<ecx>, _BYTE *a2@<edi>, int *a3@<esi>)
{
  int result; // eax

  do
  {
    result = *a3++;
    *a2++ = BYTE1(result);
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
