// fclose  @0x4262E-0x4265B
// Hex-Rays decompilation, verbatim.
int __cdecl fclose(int a1)
{
  _DWORD *i; // eax
  int v3; // ebx

  for ( i = (_DWORD *)dword_6A300; ; i = (_DWORD *)*i )
  {
    if ( i == nullptr )
      return -1;
    v3 = i[1];
    if ( a1 == v3 )
      break;
  }
  return _shutdown_stream(a1: v3, a2: 1);
}
