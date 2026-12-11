// sub_12B20  @0x12B20-0x12C05
// Hex-Rays decompilation, verbatim.
int sub_12B20()
{
  int result; // eax
  int i; // [esp+0h] [ebp-8h]
  _BYTE *v2; // [esp+4h] [ebp-4h]

  dword_69CD0 = 0;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_60150 )
      break;
    dword_69CD0 = 0;
    sub_2DD20();
    v2 = (_BYTE *)sub_2CFA0(a1: i);
    dword_69D90 = 255;
    if ( v2[6] == 1 && (v2[5] & 0x81) == 0 && v2[38] == 0 )
      sub_10010(a1: i, a2: 1);
    if ( dword_69D90 != 255 )
      funcs_12A33[dword_69D90](a1: i);
    result = funcs_12A48[dword_69CF4]();
    if ( dword_69DA0 != 0 )
      break;
  }
  return result;
}
