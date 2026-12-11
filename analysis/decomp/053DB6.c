// sub_53DB6  @0x53DB6-0x53DE6
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53DB6@<ax>(unsigned int a1@<ecx>, _DWORD *a2@<edi>, __int16 *a3@<esi>)
{
  __int16 result; // ax
  int v4; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_61500 )
      break;
    result = *a3;
    v4 = ((unsigned int)qword_6150C + (unsigned __int64)a1) >> 32;
    a1 += qword_6150C;
    a3 = (__int16 *)((char *)a3 + *((_DWORD *)&qword_6150C + v4 + 1));
    *a2 += result;
    a2[1] += result;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_61508 );
  return result;
}
