// sub_53A53  @0x53A53-0x53A93
// Hex-Rays decompilation, verbatim.
int __usercall sub_53A53@<eax>(
        int result@<eax>,
        unsigned int a2@<ecx>,
        __int16 a3@<bx>,
        _DWORD *a4@<edi>,
        _BYTE *a5@<esi>)
{
  int v5; // ebp

  do
  {
    if ( (unsigned int)a5 >= dword_61500 )
      break;
    BYTE1(result) = *a5;
    HIBYTE(a3) = a5[1];
    result ^= 0x8000u;
    a3 ^= 0x8000u;
    v5 = ((unsigned int)qword_6150C + (unsigned __int64)a2) >> 32;
    a2 += qword_6150C;
    a5 += *((_DWORD *)&qword_6150C + v5 + 1);
    *a4 += (__int16)result;
    a4[1] += a3;
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_61508 );
  return result;
}
