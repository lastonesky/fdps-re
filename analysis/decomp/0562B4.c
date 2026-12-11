// __CmpBigInt  @0x562B4-0x562EE
// Hex-Rays decompilation, verbatim.
// Watcom v9-*1.5  32bit DOS runtime
int __usercall _CmpBigInt@<eax>(int a1@<ecx>, int a2@<edi>)
{
  __int64 v2; // rax
  unsigned int *v3; // edi
  unsigned int v4; // ecx
  unsigned int v5; // edx
  int result; // eax
  _BOOL1 v7; // cf
  unsigned int *i; // edi
  _BOOL1 v9; // cf

  v2 = ((__int64 (__cdecl *)(int))loc_563C3)(a1);
  v3 = (unsigned int *)(a2 + 8 * (v2 + 1));
  v4 = *(_DWORD *)HIDWORD(v2);
  v5 = *(_DWORD *)(HIDWORD(v2) + 4);
  for ( result = 0; ; ++result )
  {
    v7 = v5 < *v3;
    if ( v5 == *v3 )
      v7 = v4 < v3[1];
    if ( v7 )
      break;
    v3 += 2;
  }
  for ( i = v3 - 2; ; i -= 2 )
  {
    v9 = v5 < *i;
    if ( v5 == *i )
      v9 = v4 < i[1];
    if ( !v9 )
      break;
    --result;
  }
  return result;
}
