// sub_47220  @0x47220-0x47266
// Hex-Rays decompilation, verbatim.
int __cdecl sub_47220(int a1)
{
  int v1; // edx
  int v2; // ecx
  int result; // eax

  if ( a1 != 0 )
  {
    v1 = *(_DWORD *)(a1 + 4);
    if ( v1 != 1 && v1 != 2 )
    {
      v2 = *(_DWORD *)(a1 + 2124);
      *(_DWORD *)(a1 + 4) = 2;
      if ( v2 != 0 )
        result = (*(int (__cdecl **)(int))(a1 + 2124))(a1);
      if ( *(_DWORD *)(a1 + 2128) != 0 )
        return (*(int (__cdecl **)(int))(a1 + 2128))(a1);
    }
  }
  return result;
}
