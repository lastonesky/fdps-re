// _fsopen  @0x4239F-0x423CE
// Hex-Rays decompilation, verbatim.
int __cdecl fsopen(int a1, unsigned __int8 *a2, char a3)
{
  int v3; // eax
  int v4; // edx

  v3 = _allocfp(a1: 0);
  v4 = v3;
  if ( v3 != 0 )
    return _doopen(a1, a2, a3, a4: v3);
  return v4;
}
