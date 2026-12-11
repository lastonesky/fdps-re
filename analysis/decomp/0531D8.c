// sub_531D8  @0x531D8-0x53237
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_531D8@<ax>(int a1@<ecx>, _WORD *a2@<edi>, int *a3@<esi>)
{
  int v3; // eax
  int v4; // edx
  __int16 v5; // ax
  __int16 v6; // dx
  __int16 result; // ax
  char v8; // t0
  char v9; // t1

  do
  {
    v3 = *a3;
    v4 = a3[1];
    a3 += 2;
    if ( v3 > 0x7FFF )
    {
      LOWORD(v3) = 0x7FFF;
    }
    else if ( v3 < -32768 )
    {
      LOWORD(v3) = 0x8000;
    }
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    v5 = v3 ^ 0x8000;
    v6 = v4 ^ 0x8000;
    v8 = v5;
    LOBYTE(result) = HIBYTE(v5);
    HIBYTE(result) = v8;
    v9 = v6;
    LOBYTE(v6) = HIBYTE(v6);
    HIBYTE(v6) = v9;
    *a2 = result;
    a2[1] = v6;
    a2 += 2;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
