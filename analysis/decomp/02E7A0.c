// sub_2E7A0  @0x2E7A0-0x2E839
// Hex-Rays decompilation, verbatim.
int sub_2E7A0()
{
  int result; // eax
  int i; // [esp+Ch] [ebp-Ch]
  _BYTE *v2; // [esp+10h] [ebp-8h]
  int v3; // [esp+14h] [ebp-4h]

  v3 = 1;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_60150 )
      break;
    v2 = (_BYTE *)(80 * i + dword_69CD8);
    if ( (v2[5] & 0x81) == 0 && v2[6] == 2 && v2[38] == 0 )
      v3 = 0;
  }
  if ( v3 == 1 )
    return sub_1E3C0();
  return result;
}
