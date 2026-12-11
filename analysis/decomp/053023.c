// sub_53023  @0x53023-0x53055
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_53023@<ax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int v3; // eax
  __int16 v4; // ax
  __int16 result; // ax
  char v6; // t0

  do
  {
    v3 = *a3++;
    if ( v3 > 0x7FFF )
    {
      LOWORD(v3) = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      LOWORD(v3) = 0x8000;
    }
    v4 = v3 ^ 0x8000;
    v6 = v4;
    LOBYTE(result) = HIBYTE(v4);
    HIBYTE(result) = v6;
    *a2++ = result;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
