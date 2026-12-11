// sub_55D20  @0x55D20-0x55D43
// Hex-Rays decompilation, verbatim.
void *__userpurge __spoils<> sub_55D20@<edx>(int a1@<eax>, void *result@<edx>, const void *a3@<ebx>)
{
  if ( byte_6044E == 9 )
  {
    __asm { int     21h; DOS - GET DISK TRANSFER AREA ADDRESS }
    qmemcpy(result, a3, 43);
  }
  return result;
}
