// sub_53E17  @0x53E17-0x53E4E
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53E17@<ax>(unsigned int a1@<ecx>, _DWORD *a2@<edi>, __int16 *a3@<esi>)
{
  __int16 result; // ax
  __int16 v4; // bx
  int v5; // ebp

  do
  {
    if ( (unsigned int)a3 >= dword_61500 )
      break;
    result = *a3;
    v4 = a3[1];
    v5 = ((unsigned int)qword_6150C + (unsigned __int64)a1) >> 32;
    a1 += qword_6150C;
    a3 = (__int16 *)((char *)a3 + *((_DWORD *)&qword_6150C + v5 + 1));
    *a2 += result;
    a2[1] += v4;
    a2 += 2;
  }
  while ( (unsigned int)a2 < dword_61508 );
  return result;
}
