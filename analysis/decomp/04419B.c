// __AdjustAmount  @0x4419B-0x44211
// Hex-Rays decompilation, verbatim.
bool __cdecl _AdjustAmount(unsigned int *a1)
{
  int v1; // ebx
  int v3; // ebx
  unsigned int v4; // ebx
  unsigned int v5; // ebx

  v1 = *a1 + 3;
  LOBYTE(v1) = v1 & 0xFC;
  if ( v1 == 0 )
    return false;
  v3 = byte_6044E == 1 && byte_6044F == 0 || byte_6044E == 9 ? v1 + 8 : v1 - _LastFree();
  *a1 = v3;
  v4 = v3 + 60;
  if ( v4 < *a1 )
    return false;
  if ( v4 < dword_613C4 )
  {
    v4 = dword_613C4;
    LOBYTE(v4) = dword_613C4 & 0xFE;
  }
  *a1 = v4;
  v5 = v4 + 4095;
  if ( v5 < *a1 )
    return false;
  LOWORD(v5) = v5 & 0xF000;
  *a1 = v5;
  return v5 != 0;
}
