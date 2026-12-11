// sub_53855  @0x53855-0x53876
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53855@<ax>(__int16 result@<ax>, _DWORD *a2@<edi>, _BYTE *a3@<esi>)
{
  do
  {
    if ( (unsigned int)a3 >= dword_61500 )
      break;
    HIBYTE(result) = *a3;
    a3 += 2;
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_61508 );
  return result;
}
