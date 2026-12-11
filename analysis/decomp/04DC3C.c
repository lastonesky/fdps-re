// radix_value  @0x4DC3C-0x4DC6B
// Hex-Rays decompilation, verbatim.
int __cdecl radix_value(int a1)
{
  int v2; // eax

  if ( a1 >= 48 && a1 <= 57 )
    return a1 - 48;
  v2 = tolower(a1);
  if ( v2 < 97 || v2 > 102 )
    return 16;
  else
    return v2 - 87;
}
