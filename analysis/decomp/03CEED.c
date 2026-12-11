// sub_3CEED  @0x3CEED-0x3CF42
// Hex-Rays decompilation, verbatim.
int __cdecl sub_3CEED(int a1)
{
  int result; // eax
  int v2; // ebx
  int v3; // esi

  dword_6037C = 0;
  result = open(a1, a2: 512);
  v2 = result;
  if ( result == -1 )
  {
    dword_6037C = 3;
  }
  else
  {
    v3 = filelength(a1: result);
    if ( v3 == -1 )
      dword_6037C = 5;
    close(a1: v2);
    return v3;
  }
  return result;
}
