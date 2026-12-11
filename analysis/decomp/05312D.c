// sub_5312D  @0x5312D-0x53188
// Hex-Rays decompilation, verbatim.
int __usercall sub_5312D@<eax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int v3; // eax
  int v4; // edx
  int result; // eax

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      v3 = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      v3 = -32768;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    result = v3 ^ 0x8000;
    *a2 = v4 ^ 0x8000;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
