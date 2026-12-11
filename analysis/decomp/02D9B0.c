// sub_2D9B0  @0x2D9B0-0x2DA78
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2D9B0(int a1, int *a2)
{
  int v3; // [esp+0h] [ebp-Ch]
  int v4; // [esp+0h] [ebp-Ch]
  int i; // [esp+4h] [ebp-8h]
  int j; // [esp+4h] [ebp-8h]

  v3 = dword_69CD8;
  *a2 = 0;
  for ( i = 0; i < dword_60150; ++i )
  {
    if ( *(unsigned __int8 *)(v3 + 8) == a1 )
    {
      *a2 = v3;
      if ( sub_109B0(a1: i) == 0 )
        return i;
    }
    v3 += 80;
  }
  if ( a2 == nullptr )
  {
    v4 = dword_64108;
    for ( j = 0; j < dword_64114; ++j )
    {
      if ( *(unsigned __int8 *)(v4 + 8) == a1 )
        MEMORY[0] = v4;
      v4 += 80;
    }
  }
  return -1;
}
