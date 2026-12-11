// sub_2E6A0  @0x2E6A0-0x2E792
// Hex-Rays decompilation, verbatim.
int sub_2E6A0()
{
  int result; // eax
  _WORD *v1; // eax
  int j; // [esp+4h] [ebp-1Ch]
  int i; // [esp+8h] [ebp-18h]
  int v4; // [esp+10h] [ebp-10h]
  int v5; // [esp+14h] [ebp-Ch]
  int v6; // [esp+18h] [ebp-8h]
  int v7; // [esp+1Ch] [ebp-4h]

  v4 = *(__int16 *)(dword_69CB0[0] + 7);
  v5 = *(__int16 *)(dword_69CB0[0] + 9);
  v6 = *(__int16 *)(dword_60148 + 7);
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= v5 )
      break;
    for ( j = 0; j < v4; ++j )
    {
      sub_2B790(a1: j, a2: i);
      v7 = byte_69D08 & 0x60;
      if ( (v7 == 32 || v7 == 96) && byte_640D8[word_69D06] != 0 )
      {
        v1 = (_WORD *)(dword_69CB0[0] + 2 * (j + v4 * i) + 11);
        ++*v1;
        *(_BYTE *)(dword_60148 + j + v6 * i + 16) = 0;
      }
    }
  }
  return result;
}
