// __leapyear  @0x52155-0x5218E
// Hex-Rays decompilation, verbatim.
bool __cdecl _leapyear(int a1)
{
  return (a1 & 3) == 0 && (a1 % 100 != 0 || a1 % 400 == 0);
}
