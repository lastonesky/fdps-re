// file_putc  @0x4CC6F-0x4CC8F
// Hex-Rays decompilation, verbatim.
int __cdecl file_putc(int *a1, int a2)
{
  int result; // eax

  result = fputc(a1: a2, a2: *a1);
  ++a1[4];
  return result;
}
