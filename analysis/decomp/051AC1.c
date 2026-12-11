// __getctime  @0x51AC1-0x51B82
// Hex-Rays decompilation, verbatim.
int __usercall _getctime@<eax>(char a1@<al>, __int16 a2@<dx>, int a3@<ecx>, _DWORD *a4)
{
  int v4; // ecx

  __asm { int     21h; DOS - GET CURRENT DATE }
  LOBYTE(a3) = a3 - 108;
  BYTE1(a3) = a1;
  v4 = a3 << 16;
  LOWORD(v4) = a2;
  a4[5] = BYTE2(v4);
  a4[4] = HIBYTE(a2) - 1;
  a4[3] = (unsigned __int8)a2;
  __asm { int     21h; DOS - GET CURRENT TIME }
  v4 <<= 16;
  a4[2] = HIBYTE(v4);
  a4[1] = BYTE2(v4);
  *a4 = HIBYTE(a2);
  __asm { int     21h; DOS - GET CURRENT DATE }
  a4[8] = -1;
  return 10 * (unsigned __int8)a2;
}
