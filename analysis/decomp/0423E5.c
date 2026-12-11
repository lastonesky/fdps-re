// close_file  @0x423E5-0x42448
// Hex-Rays decompilation, verbatim.
int __cdecl close_file(int a1)
{
  _DWORD *i; // eax
  int v2; // edx
  int *j; // edx
  int *v5; // eax
  int v6; // edx

  for ( i = (_DWORD *)dword_6A300; i != nullptr; i = (_DWORD *)*i )
  {
    v2 = i[1];
    if ( a1 == v2 )
    {
      if ( (*(_BYTE *)(v2 + 12) & 3) != 0 )
        _doclose(a1: v2, a2: 1);
      return a1;
    }
  }
  for ( j = &dword_6A2FC; ; j = (int *)*j )
  {
    v5 = (int *)*j;
    if ( *j == 0 )
      break;
    if ( a1 == v5[1] )
    {
      *j = *v5;
      v6 = dword_6A300;
      dword_6A300 = (int)v5;
      *v5 = v6;
      return a1;
    }
  }
  _set_errno(a1: 4);
  return 0;
}
