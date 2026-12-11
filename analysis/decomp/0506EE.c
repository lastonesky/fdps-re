// sub_506EE  @0x506EE-0x50734
// Hex-Rays decompilation, verbatim.
int __fastcall sub_506EE(signed int a1, int a2)
{
  int v2; // ebx
  __int16 v3; // dx
  unsigned int v4; // ecx
  signed int v5; // eax
  __int16 v6; // cx
  signed int v7; // edx

  v2 = a2;
  if ( a1 >= 0 )
  {
    v2 = a2;
    v3 = 0x3FFF;
  }
  else
  {
    a1 = -a1;
    v3 = -16385;
  }
  if ( a1 != 0 )
  {
    _BitScanReverse(&v4, a1);
    v5 = a1 << (31 - v4);
    v6 = v3 + (unsigned __int8)v4;
    v7 = v5;
  }
  else
  {
    v7 = 0;
    v6 = 0;
  }
  *(_DWORD *)v2 = 0;
  *(_DWORD *)(v2 + 4) = v7;
  *(_WORD *)(v2 + 8) = v6;
  return 0;
}
