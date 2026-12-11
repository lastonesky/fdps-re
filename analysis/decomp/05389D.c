// sub_5389D  @0x5389D-0x538BE
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_5389D@<ax>(__int16 result@<ax>, _DWORD *a2@<edi>, unsigned int a3@<esi>)
{
  do
  {
    if ( a3 >= dword_61500 )
      break;
    HIBYTE(result) = *(_BYTE *)(a3 + 1);
    a3 += 2;
    *a2++ += result;
  }
  while ( (unsigned int)a2 < dword_61508 );
  return result;
}
