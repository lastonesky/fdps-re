// sub_53C97  @0x53C97-0x53CC1
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53C97@<ax>(__int16 result@<ax>, unsigned int a2@<ecx>, _DWORD *a3@<edi>, _BYTE *a4@<esi>)
{
  do
  {
    if ( (unsigned int)a4 >= dword_61500 )
      break;
    HIBYTE(result) = *a4;
    a4 = (_BYTE *)((qword_6150C + __PAIR64__((unsigned int)a4, a2)) >> 32);
    a2 += qword_6150C;
    *a3 += result;
    a3[1] += result;
    a3 += 2;
  }
  while ( (unsigned int)a3 < dword_61508 );
  return result;
}
