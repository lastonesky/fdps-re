// sub_52A3B  @0x52A3B-0x52A4F
// Hex-Rays decompilation, verbatim.
char __usercall sub_52A3B@<al>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int v3; // edx
  int v4; // eax

  do
  {
    v4 = *a3;
    v3 = a3[1];
    a3 += 2;
    LOBYTE(v4) = BYTE1(v3);
    *a2++ = v4;
    --a1;
  }
  while ( a1 != 0 );
  return v4;
}
