// sub_46EA0  @0x46EA0-0x46ECC
// Hex-Rays decompilation, verbatim.
int __cdecl sub_46EA0(int a1)
{
  int v1; // ebx
  int v2; // eax
  int v3; // edx

  v1 = 0;
  v2 = 0;
  if ( *(int *)(a1 + 96) > 0 )
  {
    v3 = *(_DWORD *)(a1 + 92);
    do
    {
      if ( *(_DWORD *)(v3 + 4) == 4 )
        ++v1;
      ++v2;
      v3 += 2196;
    }
    while ( v2 < *(_DWORD *)(a1 + 96) );
  }
  return v1;
}
