// setbuf  @0x45935-0x45962
// Hex-Rays decompilation, verbatim.
int __cdecl setbuf(int a1, int a2)
{
  int v2; // eax

  v2 = 256;
  if ( a2 == 0 )
    v2 = 1024;
  return setvbuf(a1, a2, a3: v2, a4: 4096);
}
