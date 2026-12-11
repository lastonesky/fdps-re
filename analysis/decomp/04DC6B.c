// cgetw  @0x4DC6B-0x4DC92
// Hex-Rays decompilation, verbatim.
int __cdecl cgetw(int a1)
{
  int v1; // eax
  int result; // eax

  v1 = *(_DWORD *)(a1 + 12);
  *(_DWORD *)(a1 + 12) = v1 - 1;
  if ( v1 == 0 )
    return -1;
  result = (*(int (__cdecl **)(int))a1)(a1);
  if ( (*(_BYTE *)(a1 + 16) & 2) != 0 )
    return -1;
  return result;
}
