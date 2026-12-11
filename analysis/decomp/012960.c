// sub_12960  @0x12960-0x12B19
// Hex-Rays decompilation, verbatim.
int sub_12960()
{
  int result; // eax
  int i; // [esp+0h] [ebp-8h]
  int j; // [esp+0h] [ebp-8h]
  _BYTE *v3; // [esp+4h] [ebp-4h]
  _BYTE *v4; // [esp+4h] [ebp-4h]

  for ( i = 0; i < dword_60150; ++i )
  {
    dword_69CD0 = 0;
    sub_2DD20();
    v3 = (_BYTE *)sub_2CFA0(a1: i);
    dword_69D90 = 255;
    if ( v3[6] == 0 && (v3[5] & 0x81) == 0 && v3[38] == 0 )
    {
      sub_13420(a1: i, a2: 0);
      sub_13040(a1: i, a2: 0);
      if ( dword_63F88 >= 6 || dword_63F8C >= 6 )
        sub_10010(a1: i, a2: 0);
    }
    if ( dword_69D90 != 255 )
      funcs_12A33[dword_69D90](a1: i);
    result = funcs_12A48[dword_69CF4]();
    if ( dword_69DA0 != 0 )
      return result;
  }
  for ( j = 0; ; ++j )
  {
    result = j;
    if ( j >= dword_60150 )
      break;
    v4 = (_BYTE *)sub_2CFA0(a1: j);
    dword_69D90 = 255;
    if ( v4[6] == 0 && (v4[5] & 0x81) == 0 && v4[38] == 0 )
      sub_10010(a1: j, a2: 0);
    if ( dword_69D90 != 255 )
      funcs_12A33[dword_69D90](a1: j);
    result = funcs_12A48[dword_69CF4]();
    if ( dword_69DA0 != 0 )
      break;
  }
  return result;
}
