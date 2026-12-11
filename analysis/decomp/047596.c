// sub_47596  @0x47596-0x475CC
// Hex-Rays decompilation, verbatim.
void __usercall sub_47596(int a1@<eax>, int a2)
{
  if ( *(_DWORD *)(a2 + 2164) != 0 )
    a1 = (*(int (__cdecl **)(int))(a2 + 2164))(a1: a2);
  if ( *(int *)(a2 + 2188) > 0 )
    sub_3EBFE(a1, a2);
  *(_DWORD *)(a2 + 2188) = -1;
}
