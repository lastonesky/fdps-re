// sub_5409B  @0x5409B-0x540CC
// Hex-Rays decompilation, verbatim.
char __usercall sub_5409B@<al>(int a1@<eax>, int a2@<edx>, unsigned int a3@<ecx>, _DWORD *a4@<edi>, _BYTE *a5@<esi>)
{
  do
  {
    if ( (unsigned int)a5 >= dword_61500 )
      break;
    LOBYTE(a1) = *a5;
    a5 = (_BYTE *)((qword_6150C + __PAIR64__((unsigned int)a5, a3)) >> 32);
    a3 += qword_6150C;
    *a4 += *(_DWORD *)(a2 + 4 * a1);
    a4[1] += *(_DWORD *)(a2 + 4 * a1 + 1024);
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_61508 );
  return a1;
}
