// ftell  @0x4BF9C-0x4BFD0
// Hex-Rays decompilation, verbatim.
int __cdecl ftell(int a1)
{
  int result; // eax
  int v2; // edx
  int v3; // ecx

  result = tell(a1: *(_DWORD *)(a1 + 16));
  v2 = result;
  if ( result != -1 )
  {
    v3 = *(_DWORD *)(a1 + 4);
    if ( v3 != 0 )
    {
      if ( (*(_BYTE *)(a1 + 13) & 0x10) != 0 )
      {
        result += v3;
        return result;
      }
      return result - v3;
    }
    return v2;
  }
  return result;
}
