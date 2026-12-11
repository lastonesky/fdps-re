// tolower  @0x4BB38-0x4BB4A
// Hex-Rays decompilation, verbatim.
int __cdecl tolower(int a1)
{
  int result; // eax

  result = a1;
  if ( a1 >= 65 && a1 <= 90 )
    return a1 + 32;
  return result;
}
