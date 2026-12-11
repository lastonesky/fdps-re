// sub_53FD8  @0x53FD8-0x53FFA
// Hex-Rays decompilation, verbatim.
char __usercall sub_53FD8@<al>(int a1@<eax>, int a2@<edx>, _DWORD *a3@<edi>, unsigned int a4@<esi>)
{
  do
  {
    if ( a4 >= dword_61500 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a4 + 1);
    a4 += 4;
    *a3++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a3 < dword_61508 );
  return a1;
}
