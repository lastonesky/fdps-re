// sub_5426A  @0x5426A-0x5429A
// Hex-Rays decompilation, verbatim.
char __usercall sub_5426A@<al>(
        int a1@<eax>,
        int a2@<edx>,
        unsigned int a3@<ecx>,
        _DWORD *a4@<edi>,
        unsigned int a5@<esi>)
{
  int v5; // ebp

  do
  {
    if ( a5 >= dword_61500 )
      break;
    LOBYTE(a1) = *(_BYTE *)(a5 + 3);
    v5 = ((unsigned int)qword_6150C + (unsigned __int64)a3) >> 32;
    a3 += qword_6150C;
    a5 += *((_DWORD *)&qword_6150C + v5 + 1);
    *a4++ += *(_DWORD *)(a2 + 4 * a1);
  }
  while ( (unsigned int)a4 < dword_61508 );
  return a1;
}
