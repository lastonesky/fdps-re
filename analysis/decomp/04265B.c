// __shutdown_stream  @0x4265B-0x42681
// Hex-Rays decompilation, verbatim.
int __cdecl _shutdown_stream(int a1, int a2)
{
  int v2; // ebx

  v2 = _doclose(a1, a2);
  _freefp(a1);
  return v2;
}
