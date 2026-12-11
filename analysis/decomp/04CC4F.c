// zupstr  @0x4CC4F-0x4CC6F
// Hex-Rays decompilation, verbatim.
void __cdecl zupstr(_BYTE *a1)
{
  while ( *a1 != 0 )
  {
    *a1 = toupper(a1: (unsigned __int8)*a1);
    ++a1;
  }
  JUMPOUT(0x4C7A2);
}
