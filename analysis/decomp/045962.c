// time  @0x45962-0x45999
// Hex-Rays decompilation, verbatim.
int __cdecl time(_DWORD *a1)
{
  int result; // eax
  _DWORD v2[10]; // [esp+0h] [ebp-28h] BYREF

  if ( (int)_getctime(a1: v2) >= 500 )
    ++v2[0];
  result = mktime(a1: v2);
  if ( a1 != nullptr )
    *a1 = result;
  return result;
}
