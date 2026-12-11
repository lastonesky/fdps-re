// sub_52FF8  @0x52FF8-0x53023
// Hex-Rays decompilation, verbatim.
int __usercall sub_52FF8@<eax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int result; // eax

  do
  {
    result = *a3++;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    *a2++ = result;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
