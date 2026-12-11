// sub_52E34  @0x52E34-0x52E82
// Hex-Rays decompilation, verbatim.
char __usercall sub_52E34@<al>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int v3; // eax
  int v4; // edx

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      BYTE1(v3) = 127;
    }
    else if ( v3 < -32768 )
    {
      BYTE1(v3) = 0x80;
    }
    if ( v4 > 0x7FFF )
    {
      BYTE1(v4) = 127;
    }
    else if ( v4 < -32768 )
    {
      BYTE1(v4) = 0x80;
    }
    LOBYTE(v3) = BYTE1(v4);
    *a2++ = v3;
    --a1;
  }
  while ( a1 != 0 );
  return v3;
}
