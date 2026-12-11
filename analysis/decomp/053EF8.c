// sub_53EF8  @0x53EF8-0x53F19
// Hex-Rays decompilation, verbatim.
char __usercall sub_53EF8@<al>(int a1@<eax>, int a2@<edx>, _DWORD *a3@<edi>, _BYTE *a4@<esi>)
{
  do
  {
    if ( (unsigned int)a4 >= dword_61500 )
      break;
    LOBYTE(a1) = *a4;
    a4 += 2;
    *a3++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a3 < dword_61508 );
  return a1;
}
