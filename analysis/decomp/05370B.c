// sub_5370B  @0x5370B-0x5372F
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_5370B@<ax>(_DWORD *a1@<edi>, _WORD *a2@<esi>)
{
  __int16 result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_61500 )
      break;
    result = *a2++ ^ 0x8000;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_61508 );
  return result;
}
