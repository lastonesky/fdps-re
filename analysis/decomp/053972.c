// sub_53972  @0x53972-0x53995
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53972@<ax>(_DWORD *a1@<edi>, unsigned int a2@<esi>)
{
  __int16 result; // ax

  do
  {
    if ( a2 >= dword_61500 )
      break;
    result = *(_WORD *)(a2 + 2);
    a2 += 4;
    *a1++ += result;
  }
  while ( (unsigned int)a1 < dword_61508 );
  return result;
}
