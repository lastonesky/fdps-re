// _dos_gettime  @0x42EEF-0x42F0D
// Hex-Rays decompilation, verbatim.
int __usercall dos_gettime@<eax>(__int16 a1@<dx>, __int16 a2@<cx>, _BYTE *a3)
{
  __asm { int     21h; DOS - GET CURRENT TIME }
  *a3 = HIBYTE(a2);
  a3[1] = a2;
  a3[2] = HIBYTE(a1);
  a3[3] = a1;
  return 0;
}
