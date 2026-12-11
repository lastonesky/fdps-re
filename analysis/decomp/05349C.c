// sub_5349C  @0x5349C-0x534FD
// Hex-Rays decompilation, verbatim.
__int16 __usercall sub_5349C@<ax>(int a1@<ecx>, _WORD *a2@<ebx>, _WORD *a3@<edi>, int *a4@<esi>)
{
  int v4; // eax
  int v5; // edx
  __int16 v6; // ax
  __int16 v7; // dx
  __int16 result; // ax
  char v9; // t0
  char v10; // t1

  do
  {
    v4 = *a4;
    v5 = a4[1];
    a4 += 2;
    if ( v4 > 0x7FFF )
    {
      LOWORD(v4) = 0x7FFF;
    }
    else if ( v4 < -32768 )
    {
      LOWORD(v4) = 0x8000;
    }
    if ( v5 > 0x7FFF )
    {
      LOWORD(v5) = 0x7FFF;
    }
    else if ( v5 < -32768 )
    {
      LOWORD(v5) = 0x8000;
    }
    v6 = v4 ^ 0x8000;
    v7 = v5 ^ 0x8000;
    v9 = v6;
    LOBYTE(result) = HIBYTE(v6);
    HIBYTE(result) = v9;
    v10 = v7;
    LOBYTE(v7) = HIBYTE(v7);
    HIBYTE(v7) = v10;
    *a3 = result;
    *a2 = v7;
    ++a3;
    ++a2;
    --a1;
  }
  while ( a1 != 0 );
  return result;
}
