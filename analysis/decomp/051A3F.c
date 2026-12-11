// setvbuf  @0x51A3F-0x51AC1
// Hex-Rays decompilation, verbatim.
int __cdecl setvbuf(int a1, int a2, unsigned int a3, unsigned int a4)
{
  _BOOL1 v5; // zf
  char v6; // ah
  int v7; // edx

  if ( a4 > 0x7FFFFFFF )
    return -1;
  if ( a3 < 0x200 )
  {
    v5 = a3 == 256;
  }
  else
  {
    if ( a3 <= 0x200 )
      goto LABEL_8;
    v5 = a3 == 1024;
  }
  if ( !v5 )
    return -1;
LABEL_8:
  if ( a2 != 0 && a4 == 0 )
    return -1;
  _chktty(a1);
  if ( a4 != 0 )
    *(_DWORD *)(a1 + 20) = a4;
  v6 = *(_BYTE *)(a1 + 13);
  *(_DWORD *)(a1 + 8) = a2;
  *(_BYTE *)(a1 + 13) = v6 & 0xF8;
  v7 = *(_DWORD *)(a1 + 12);
  *(_DWORD *)a1 = a2;
  *(_DWORD *)(a1 + 12) = a3 | v7;
  if ( a2 == 0 )
    _ioalloc(a1);
  return 0;
}
