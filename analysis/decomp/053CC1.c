// sub_53CC1  @0x53CC1-0x53CF0
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53CC1@<ax>(__int16 result@<ax>, unsigned int a2@<ecx>, _DWORD *a3@<edi>, _BYTE *a4@<esi>)
{
  int v4; // ebp

  do
  {
    if ( (unsigned int)a4 >= dword_61500 )
      break;
    HIBYTE(result) = *a4;
    v4 = ((unsigned int)qword_6150C + (unsigned __int64)a2) >> 32;
    a2 += qword_6150C;
    a4 += *((_DWORD *)&qword_6150C + v4 + 1);
    *a3++ += result;
  }
  while ( (unsigned int)a3 < dword_61508 );
  return result;
}
