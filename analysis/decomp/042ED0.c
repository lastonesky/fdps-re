// _dos_getdate  @0x42ED0-0x42EEF
// Hex-Rays decompilation, verbatim.
int __usercall dos_getdate@<eax>(__int16 a1@<dx>, __int16 a2@<cx>, int a3)
{
  __asm { int     21h; DOS - GET CURRENT DATE }
  *(_WORD *)(a3 + 2) = a2;
  *(_WORD *)a3 = a1;
  *(_BYTE *)(a3 + 4) = a3;
  return 0;
}
