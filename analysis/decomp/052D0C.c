// sub_52D0C  @0x52D0C-0x52D34
// Hex-Rays decompilation, verbatim.
int __usercall sub_52D0C@<eax>(int a1@<ecx>, _BYTE *a2@<edi>, int *a3@<esi>)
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
    *a2++ = BYTE1(result);
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
