// memset  @0x42A40-0x42A62
// Hex-Rays decompilation, verbatim.
int __usercall memset@<eax>(int a1@<ebx>, int a2, int a3, int a4)
{
  int v4; // edx

  v4 = a3;
  BYTE1(v4) = a3;
  v4 <<= 8;
  LOBYTE(v4) = BYTE1(v4);
  v4 <<= 8;
  LOBYTE(v4) = BYTE1(v4);
  _STOSB(a1: a2, a2: v4, a3: a1, a4);
  return a2;
}
