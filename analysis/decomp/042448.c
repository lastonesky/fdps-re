// freopen  @0x42448-0x4247D
// Hex-Rays decompilation, verbatim.
int __cdecl freopen(int a1, unsigned __int8 *a2, int a3)
{
  int result; // eax

  result = close_file(a1: a3);
  if ( result != 0 )
  {
    *(_DWORD *)(result + 12) &= 0x4000u;
    return _doopen(a1, a2, a3: 0, a4: result);
  }
  return result;
}
