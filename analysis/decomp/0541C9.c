// sub_541C9  @0x541C9-0x54200
// Hex-Rays decompilation, verbatim.
char __usercall sub_541C9@<al>(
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
    LOBYTE(a1) = *(_BYTE *)(a5 + 1);
    v5 = ((unsigned int)qword_6150C + (unsigned __int64)a3) >> 32;
    a3 += qword_6150C;
    a5 += *((_DWORD *)&qword_6150C + v5 + 1);
    *a4 += *(_DWORD *)(a2 + 4 * a1);
    a4[1] += *(_DWORD *)(a2 + 4 * a1 + 1024);
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_61508 );
  return a1;
}
