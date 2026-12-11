// sub_49DC0  @0x49DC0-0x49E31
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_49DC0(int a1)
{
  int v1; // eax
  int v2; // edx
  _DWORD *v4; // esi
  _DWORD *v5; // eax

  sub_3D7B4();
  v1 = 0;
  if ( *(int *)(a1 + 28) > 0 )
  {
    v2 = *(_DWORD *)(a1 + 24);
    do
    {
      if ( *(_DWORD *)(v2 + 4) == 1 )
        break;
      ++v1;
      v2 += 1748;
    }
    while ( v1 < *(_DWORD *)(a1 + 28) );
  }
  if ( v1 == *(_DWORD *)(a1 + 28) )
  {
    strcpy(&byte_69EF0, "Out of sequence handles\n");
    sub_3D7B9(a1: v1);
    return nullptr;
  }
  else
  {
    v4 = (_DWORD *)(1748 * v1 + *(_DWORD *)(a1 + 24));
    v4[1] = 2;
    v5 = sub_48BF0(a1: v4);
    sub_3D7B9(a1: (int)v5);
    return v4;
  }
}
