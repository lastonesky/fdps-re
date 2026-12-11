// time_less  @0x52593-0x525C9
// Hex-Rays decompilation, verbatim.
int __cdecl time_less(_DWORD *a1, _DWORD *a2)
{
  int v2; // ecx
  int v3; // esi
  int v4; // ebx
  int v5; // ecx
  int v6; // ebp

  v2 = a1[2];
  v3 = a2[2];
  v4 = 0;
  if ( v2 < v3 )
    return 1;
  if ( v2 == v3 )
  {
    v5 = a1[1];
    v6 = a2[1];
    if ( v5 < v6 || v5 == v6 && *a1 < *a2 )
      return 1;
  }
  return v4;
}
