// scan_white  @0x4D33E-0x4D375
// Hex-Rays decompilation, verbatim.
int __cdecl scan_white(int a1)
{
  int i; // esi
  int v2; // eax

  for ( i = 0; ; ++i )
  {
    v2 = (*(int (__cdecl **)(int))a1)(a1);
    if ( (IsTable[(unsigned __int8)(v2 + 1)] & 2) == 0 )
      break;
  }
  if ( (*(_BYTE *)(a1 + 16) & 2) == 0 )
    (*(void (__cdecl **)(int, int))(a1 + 4))(a1: v2, a2: a1);
  return i;
}
