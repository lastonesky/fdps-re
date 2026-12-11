// sub_46ED0  @0x46ED0-0x46F3C
// Hex-Rays decompilation, verbatim.
int __cdecl sub_46ED0(int a1)
{
  int v1; // eax
  int v2; // edx
  int v4; // eax
  int v5; // esi
  int v6; // eax

  sub_3D7B4();
  v1 = 0;
  if ( *(int *)(a1 + 96) > 0 )
  {
    v2 = *(_DWORD *)(a1 + 92);
    do
    {
      if ( *(_DWORD *)(v2 + 4) == 1 )
        break;
      ++v1;
      v2 += 2196;
    }
    while ( v1 < *(_DWORD *)(a1 + 96) );
  }
  if ( v1 == *(_DWORD *)(a1 + 96) )
  {
    strcpy(&byte_69EF0, "Out of sample handles\n");
    sub_3D7B9(a1: v1);
    return 0;
  }
  else
  {
    v4 = 2196 * v1;
    v5 = v4 + *(_DWORD *)(a1 + 92);
    sub_3EC6B(a1: v4, a2: v5);
    sub_3D7B9(a1: v6);
    return v5;
  }
}
