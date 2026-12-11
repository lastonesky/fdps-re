// sub_4564A  @0x4564A-0x456ED
// Hex-Rays decompilation, verbatim.
int __usercall sub_4564A@<eax>(int a1@<eax>, int a2)
{
  int v2; // eax
  int result; // eax
  int i; // edx

  if ( *(_DWORD *)(a2 + 32) != 0 )
    a1 = (*(int (__cdecl **)(_DWORD))(a2 + 32))(a1: *(_DWORD *)(a2 + 36));
  if ( *(_DWORD *)(a2 + 28) != -1 )
    sub_3E4C1(a1, a2: *(_DWORD *)(a2 + 28));
  if ( *(_DWORD *)(a2 + 20) != 0 )
  {
    v2 = *(_DWORD *)(a2 + 24);
    if ( v2 != -1 )
      v2 = sub_3D9AC(a1: v2, a2: *(_DWORD *)(a2 + 24));
    sub_3DA33(a1: v2, a2, a3: 774, a4: 0, a5: 0);
  }
  sub_3D8A9(a1: *(_DWORD *)(a2 + 12), a2: 102, a3: *(_DWORD *)(*(_DWORD *)(a2 + 12) + 54));
  sub_3C842(a1: *(_DWORD *)(a2 + 8), a2: *(_DWORD *)a2, a3: *(_DWORD *)(a2 + 4));
  result = sub_3C792(a1: a2, a2: 40);
  for ( i = 0; i < 16; ++i )
  {
    result = 4 * i;
    if ( a2 == dword_69EB0[i] )
      dword_69EB0[i] = 0;
  }
  return result;
}
