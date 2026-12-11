// sub_53A93  @0x53A93-0x53ACD
// Hex-Rays decompilation, verbatim.
int __usercall sub_53A93@<eax>(int result@<eax>, unsigned int a2@<ecx>, _DWORD *a3@<edi>, unsigned int a4@<esi>)
{
  int v4; // ebp

  do
  {
    if ( a4 >= dword_61500 )
      break;
    BYTE1(result) = *(_BYTE *)(a4 + 1);
    result ^= 0x8000u;
    v4 = ((unsigned int)qword_6150C + (unsigned __int64)a2) >> 32;
    a2 += qword_6150C;
    a4 += *((_DWORD *)&qword_6150C + v4 + 1);
    *a3++ += (__int16)result;
  }
  while ( (unsigned int)a3 < dword_61508 );
  return result;
}
