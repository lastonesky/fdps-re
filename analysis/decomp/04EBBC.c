// sub_4EBBC  @0x4EBBC-0x4EC0A
// Hex-Rays decompilation, verbatim.
void __usercall sub_4EBBC(unsigned __int8 a1@<al>, _BYTE *a2@<ebp>)
{
  _BYTE v2[108]; // [esp-80h] [ebp-80h]

  a2[4] |= a1;
  if ( (a1 & *a2) == 0 )
  {
    qmemcpy(v2, a2, sizeof(v2));
    off_60459();
    qmemcpy(a2, v2, 108);
  }
}
