// sub_5360A  @0x5360A-0x5362B
// Hex-Rays decompilation, verbatim.
int __usercall sub_5360A@<eax>(int result@<eax>, _DWORD *a2@<edi>, _BYTE *a3@<esi>)
{
  do
  {
    if ( (unsigned int)a3 >= dword_61500 )
      break;
    BYTE1(result) = *a3;
    result ^= 0x8000u;
    ++a3;
    *a2++ += (__int16)result;
  }
  while ( (unsigned int)a2 < dword_61508 );
  return result;
}
