// sub_53CF0  @0x53CF0-0x53D25
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53CF0@<ax>(
        __int16 result@<ax>,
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
    HIBYTE(result) = *a5;
    HIBYTE(a3) = a5[1];
    v5 = ((unsigned int)qword_6150C + (unsigned __int64)a2) >> 32;
    a2 += qword_6150C;
    a5 += *((_DWORD *)&qword_6150C + v5 + 1);
    *a4 += result;
    a4[1] += a3;
    a4 += 2;
  }
  while ( (unsigned int)a4 < dword_61508 );
  return result;
}
