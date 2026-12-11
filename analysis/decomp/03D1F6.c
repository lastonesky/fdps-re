// _nfree  @0x3D1F6-0x3D254
// Hex-Rays decompilation, verbatim.
int __cdecl nfree(unsigned int a1)
{
  unsigned int i; // esi
  unsigned int v2; // edx
  int result; // eax

  for ( i = dword_60388; ; i = *(_DWORD *)(i + 8) )
  {
    v2 = *(_DWORD *)(i + 8);
    if ( v2 == 0 || i <= a1 && a1 < v2 )
      break;
  }
  result = _MemFree(a1, a2: (unsigned __int16)__DS__, a3: i);
  if ( i != dword_6038C && *(_DWORD *)(i + 20) > (unsigned int)dword_60390 )
    dword_60390 = *(_DWORD *)(i + 20);
  BYTE1(result) = 0;
  byte_69EAD = 0;
  return result;
}
