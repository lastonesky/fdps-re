// sub_537B8  @0x537B8-0x537E6
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_537B8@<ax>(_DWORD *a1@<edi>, unsigned int a2@<esi>)
{
  __int16 result; // ax

  do
  {
    if ( a2 >= dword_61500 )
      break;
    result = *(_WORD *)(a2 + 2) ^ 0x8000;
    a2 += 4;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_61508 );
  return result;
}
