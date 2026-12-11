// sub_536AD  @0x536AD-0x536D9
// Hex-Rays decompilation, verbatim.
int __usercall sub_536AD@<eax>(int result@<eax>, _DWORD *a2@<edi>, unsigned int a3@<esi>)
{
  do
  {
    if ( a3 >= dword_61500 )
      break;
    BYTE1(result) = *(_BYTE *)(a3 + 1);
    result ^= 0x8000u;
    a3 += 2;
    *a2++ += (__int16)result;
  }
  while ( (unsigned int)a2 < dword_61508 );
  return result;
}
