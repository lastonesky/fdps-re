// sub_54026  @0x54026-0x54048
// Hex-Rays decompilation, verbatim.
char __usercall sub_54026@<al>(int a1@<eax>, int a2@<edx>, _DWORD *a3@<edi>, unsigned int a4@<esi>)
{
  do
  {
    if ( a4 >= dword_61500 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a4 + 3);
    a4 += 4;
    *a3++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a3 < dword_61508 );
  return a1;
}
