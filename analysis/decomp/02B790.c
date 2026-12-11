// sub_2B790  @0x2B790-0x2B86B
// Hex-Rays decompilation, verbatim.
__int16 __cdecl sub_2B790(int a1, int a2)
{
  __int16 result; // ax
  int v3; // [esp+Ch] [ebp-4h]

  v3 = *(__int16 *)(dword_69CB0[0] + 7);
  word_69D04 = *(_WORD *)(dword_69CB0[0] + 2 * (a1 + v3 * a2) + 11);
  byte_69D09 = *(_BYTE *)(4 * word_69D04 + dword_69C98[0] + 17 + 2);
  byte_69D08 = *(_BYTE *)(4 * word_69D04 + dword_69C98[0] + 17);
  byte_69D0A = *(_BYTE *)(4 * word_69D04 + dword_69C98[0] + 17 + 1);
  byte_69D0B = *(_BYTE *)(4 * word_69D04 + dword_69C98[0] + 17 + 3);
  byte_69D0C = *(_BYTE *)(dword_60144 + 2 * (a1 + v3 * a2) + 5);
  result = *(unsigned __int8 *)(dword_60148 + a1 + *(__int16 *)(dword_60148 + 7) * a2 + 16);
  word_69D06 = (unsigned __int8)result;
  return result;
}
