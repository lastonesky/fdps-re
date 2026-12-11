// makelist  @0x4D586-0x4D5CA
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl makelist(_BYTE *a1, int a2)
{
  int v2; // eax
  _BYTE *v3; // ebx

  memset((int)a1, a2, a3: 0, a4: 32);
  v2 = (unsigned __int8)*a1;
  v3 = a1 + 1;
  if ( *a1 != 0 )
  {
    do
    {
      *(_BYTE *)((v2 >> 3) + a2) |= byte_63738[v2 & 7];
      v2 = (unsigned __int8)*v3;
      if ( *v3 == 0 )
        break;
      ++v3;
    }
    while ( v2 != 93 );
  }
  return v3;
}
