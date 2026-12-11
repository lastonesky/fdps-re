// _nexpand  @0x4CF1E-0x4CFA8
// Hex-Rays decompilation, verbatim.
unsigned int __usercall nexpand@<eax>(_DWORD *a1@<ebx>, unsigned int a2, unsigned int a3)
{
  int v3; // eax
  int v4; // edx
  unsigned int v7[4]; // [esp+0h] [ebp-10h] BYREF

  LOBYTE(a1) = (unsigned __int8)a1 & 0xFE;
  while ( 1 )
  {
    v3 = _HeapManager_expand(i: a1, a2: __DS__, a3: a2, a4: a3, a5: v7);
    v4 = v3;
    if ( v3 == 0 )
      return a2;
    if ( v3 == 1 )
      break;
    if ( byte_6044E == 1 && byte_6044F == 0 || byte_6044E == 9 )
      break;
    if ( v4 == 2 )
    {
      if ( ((unsigned __int8)a1 & 1) != 0 || _ExpandDGROUP(a1: v7[0], a2: a3, a3: v7[0]) == 0 )
        return 0;
      LOBYTE(a1) = (unsigned __int8)a1 | 1;
    }
  }
  return 0;
}
