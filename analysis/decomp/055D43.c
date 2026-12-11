// sub_55D43  @0x55D43-0x55D66
// Hex-Rays decompilation, verbatim.
const void *__userpurge __spoils<> sub_55D43@<edx>(int a1@<eax>, const void *result@<edx>, void *a3@<ebx>)
{
  if ( byte_6044E == 9 )
  {
    __asm { int     21h; DOS - GET DISK TRANSFER AREA ADDRESS }
    qmemcpy(a3, result, 43);
  }
  return result;
}
