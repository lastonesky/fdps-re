// __unlink  @0x43C0F-0x43C50
// Hex-Rays decompilation, verbatim.
int __cdecl _unlink(int a1)
{
  int v1; // edx
  int result; // eax

  if ( a1 == dword_6038C )
    dword_6038C = *(_DWORD *)(dword_6038C + 8);
  if ( a1 == dword_60388 )
    dword_60388 = *(_DWORD *)(dword_60388 + 8);
  v1 = *(_DWORD *)(a1 + 4);
  result = *(_DWORD *)(a1 + 8);
  if ( v1 != 0 )
    *(_DWORD *)(v1 + 8) = result;
  if ( result != 0 )
    *(_DWORD *)(result + 4) = v1;
  return result;
}
