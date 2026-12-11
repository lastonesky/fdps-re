// sub_52F7C  @0x52F7C-0x52FC8
// Hex-Rays decompilation, verbatim.
int __usercall sub_52F7C@<eax>(int a1@<ecx>, _BYTE *a2@<ebx>, _BYTE *a3@<edi>, int *a4@<esi>)
{
  int result; // eax
  int v5; // edx

  do
  {
    result = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    if ( v5 > 0x7FFF )
    {
      BYTE1(v5) = 127;
    }
    else if ( v5 < -32768 )
    {
      BYTE1(v5) = 0x80;
    }
    *a3 = BYTE1(v5);
    *a2 = BYTE1(result);
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
