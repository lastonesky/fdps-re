// sub_3C6F4  @0x3C6F4-0x3C74B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_3C6F4(int a1, int a2, char a3, int a4, int a5)
{
  if ( (a3 & 1) != 0 )
  {
    memcpy(a1: a4, a2: a1 + a2, a3: a5);
  }
  else
  {
    lseek(a1, a2, a3: 0);
    read(a1, a2: a4, a3: a5);
  }
  return a2 + a5;
}
