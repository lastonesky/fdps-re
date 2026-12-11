// sub_539EA  @0x539EA-0x53A19
// Hex-Rays decompilation, verbatim.
int __usercall sub_539EA@<eax>(int result@<eax>, unsigned int a2@<ecx>, _DWORD *a3@<edi>, _BYTE *a4@<esi>)
{
  do
  {
    if ( (unsigned int)a4 >= dword_61500 )
      break;
    BYTE1(result) = *a4;
    result ^= 0x8000u;
    a4 = (_BYTE *)((qword_6150C + __PAIR64__((unsigned int)a4, a2)) >> 32);
    a2 += qword_6150C;
    *a3 += (__int16)result;
    a3[1] += (__int16)result;
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_61508 );
  return result;
}
