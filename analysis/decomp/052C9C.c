// sub_52C9C  @0x52C9C-0x52CC3
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_52C9C@<ax>(int a1@<ecx>, _WORD *a2@<ebx>, _WORD *a3@<edi>, int *a4@<esi>)
{
  int v4; // eax
  int v5; // edx
  __int16 result; // ax
  char v7; // t0
  char v8; // t1

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    LOWORD(v4) = v4 ^ 0x8000;
    LOWORD(v5) = v5 ^ 0x8000;
    v7 = v4;
    LOBYTE(result) = BYTE1(v4);
    HIBYTE(result) = v7;
    v8 = v5;
    LOBYTE(v5) = BYTE1(v5);
    BYTE1(v5) = v8;
    *a3 = v5;
    *a2 = result;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
