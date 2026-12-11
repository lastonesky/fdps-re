// sub_10DA0  @0x10DA0-0x10DD8
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl sub_10DA0(int a1, int a2)
{
  _BYTE *result; // eax

  result = (_BYTE *)(dword_60144 + 2 * (a1 + a2 * *(__int16 *)dword_60144) + 4);
  *result |= 0x80u;
  return result;
}
