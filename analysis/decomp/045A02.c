// convDec  @0x45A02-0x45A3C
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl convDec(int a1, int a2, int a3)
{
  _BYTE *result; // eax

  result = (_BYTE *)(a2 + a3);
  *result = a1 / 10 + 48;
  result[1] = a1 % 10 + 48;
  return result;
}
