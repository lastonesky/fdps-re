// sub_53926  @0x53926-0x53949
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53926@<ax>(_DWORD *a1@<edi>, __int16 *a2@<esi>)
{
  __int16 result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_61500 )
      break;
    result = *a2;
    a2 += 2;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_61508 );
  return result;
}
