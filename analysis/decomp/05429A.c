// sub_5429A  @0x5429A-0x542D4
// Hex-Rays decompilation, verbatim.
char __usercall sub_5429A@<al>(
        int a1@<eax>,
        int a2@<edx>,
        unsigned int a3@<ecx>,
        int a4@<ebx>,
        _DWORD *a5@<edi>,
        unsigned int a6@<esi>)
{
  int v6; // ebp

  do
  {
    if ( a6 >= dword_61500 )
      break;
    LOBYTE(a4) = *(_BYTE *)(a6 + 1);
    LOBYTE(a1) = *(_BYTE *)(a6 + 3);
    v6 = ((unsigned int)qword_6150C + (unsigned __int64)a3) >> 32;
    a3 += qword_6150C;
    a6 += *((_DWORD *)&qword_6150C + v6 + 1);
    *a5 += *(_DWORD *)(a2 + 4 * a1);
    a5[1] += *(_DWORD *)(a2 + 4 * a4 + 1024);
    a5 += 2;
  }
  while ( (unsigned int)a5 < dword_61508 );
  return a1;
}
