// sub_52BA4  @0x52BA4-0x52BC9
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_52BA4@<ax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int v3; // eax
  int v4; // edx
  __int16 result; // ax
  char v6; // t0
  char v7; // t1

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    LOWORD(v3) = v3 ^ 0x8000;
    LOWORD(v4) = v4 ^ 0x8000;
    v6 = v3;
    LOBYTE(result) = BYTE1(v3);
    HIBYTE(result) = v6;
    v7 = v4;
    LOBYTE(v4) = BYTE1(v4);
    BYTE1(v4) = v7;
    *a2 = v4;
    a2[1] = result;
    a2 += 2;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
