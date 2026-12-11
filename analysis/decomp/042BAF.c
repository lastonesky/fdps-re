// __update_buffer  @0x42BAF-0x42BF6
// Hex-Rays decompilation, verbatim.
int __cdecl _update_buffer(int a1, int a2)
{
  int v2; // edi
  int v4; // edx

  *(_BYTE *)(a2 + 12) &= ~0x10u;
  if ( a1 > *(_DWORD *)(a2 + 4) || a1 < *(_DWORD *)(a2 + 8) - *(_DWORD *)a2 )
  {
    v4 = *(_DWORD *)(a2 + 8);
    *(_DWORD *)(a2 + 4) = 0;
    *(_DWORD *)a2 = v4;
    return 1;
  }
  else
  {
    v2 = *(_DWORD *)(a2 + 4) - a1;
    *(_DWORD *)a2 += a1;
    *(_DWORD *)(a2 + 4) = v2;
    return 0;
  }
}
