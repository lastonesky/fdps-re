// sub_52FC8  @0x52FC8-0x52FF8
// Hex-Rays decompilation, verbatim.
int __usercall sub_52FC8@<eax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int v3; // eax
  int result; // eax

  do
  {
    v3 = *a3++;
    if ( v3 > 0x7FFF )
    {
      v3 = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      v3 = -32768;
    }
    result = v3 ^ 0x8000;
    *a2++ = result;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
