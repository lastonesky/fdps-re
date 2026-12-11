// abs  @0x3D0D4-0x3D0DF
// Hex-Rays decompilation, verbatim.
int __cdecl abs(int a1)
{
  int result; // eax

  result = a1;
  if ( a1 < 0 )
    return -a1;
  return result;
}
