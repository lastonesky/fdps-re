// toupper  @0x51987-0x51999
// Hex-Rays decompilation, verbatim.
int __cdecl toupper(int a1)
{
  int result; // eax

  result = a1;
  if ( a1 >= 97 && a1 <= 122 )
    return a1 - 32;
  return result;
}
