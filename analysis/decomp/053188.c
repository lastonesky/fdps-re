// sub_53188  @0x53188-0x531D8
// Hex-Rays decompilation, verbatim.
int __usercall sub_53188@<eax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int result; // eax
  int v4; // edx

  do
  {
    result = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( result > 0x7FFF )
    {
      result = 0x7FFF;
    }
    else if ( result < -32768 )
    {
      result = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    *a2 = v4;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
