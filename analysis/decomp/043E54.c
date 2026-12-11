// __LastFree  @0x43E54-0x43E9F
// Hex-Rays decompilation, verbatim.
int _LastFree()
{
  int v0; // edx
  int v1; // ebx

  if ( dword_60388 == 0 )
    return 0;
  v0 = *(_DWORD *)(dword_60388 + 36);
  v1 = v0 + *(_DWORD *)v0 + 4;
  if ( (unsigned __int8)byte_6044E >= 2u && (unsigned __int8)byte_6044E <= 8u && byte_60450 == 0 )
    dword_60420 = __segmentlimit(__DS__) + 1;
  if ( v1 == dword_60420 )
    return *(_DWORD *)v0;
  else
    return 0;
}
