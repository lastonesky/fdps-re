// sub_53A19  @0x53A19-0x53A53
// Hex-Rays decompilation, verbatim.
int __usercall sub_53A19@<eax>(int result@<eax>, unsigned int a2@<ecx>, _DWORD *a3@<edi>, _BYTE *a4@<esi>)
{
  int v4; // ebp

  do
  {
    if ( (unsigned int)a4 >= dword_61500 )
      break;
    BYTE1(result) = *a4;
    result ^= 0x8000u;
    v4 = ((unsigned int)qword_6150C + (unsigned __int64)a2) >> 32;
    a2 += qword_6150C;
    a4 += *((_DWORD *)&qword_6150C + v4 + 1);
    *a3++ += (__int16)result;
  }
  while ( (unsigned int)a3 < dword_61508 );
  return result;
}
