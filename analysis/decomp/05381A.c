// sub_5381A  @0x5381A-0x53836
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_5381A@<ax>(__int16 result@<ax>, _DWORD *a2@<edi>, _BYTE *a3@<esi>)
{
  do
  {
    if ( (unsigned int)a3 >= dword_61500 )
      break;
    HIBYTE(result) = *a3++;
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_61508 );
  return result;
}
