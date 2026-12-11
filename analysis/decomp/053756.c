// sub_53756  @0x53756-0x53784
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53756@<ax>(_DWORD *a1@<edi>, _WORD *a2@<esi>)
{
  __int16 result; // ax

  do
  {
    if ( (unsigned int)a2 >= dword_61500 )
      break;
    result = *a2 ^ 0x8000;
    a2 += 2;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_61508 );
  return result;
}
