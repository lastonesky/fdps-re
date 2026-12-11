// sub_3B660  @0x3B660-0x3B6FF
// Hex-Rays decompilation, verbatim.
int sub_3B660()
{
  int result; // eax
  int v1; // [esp+0h] [ebp-8h]
  int v2; // [esp+4h] [ebp-4h]

  sub_39B80();
  v1 = sub_34290(a1: 0, a2: 179);
  v2 = sub_34290(a1: 3, a2: 220);
  if ( v1 == -1 || v2 == -1 )
  {
    sub_21620(a1: (int)aWin26Dat, a2: aWin26Dat);
    result = sub_1BA10();
    byte_643EB = 1;
  }
  else
  {
    sub_25C90(a1: 0, a2: v1);
    sub_25C90(a1: 3, a2: v2);
    sub_21620(a1: (int)aWinga26Dat, a2: aWinga26Dat);
    result = sub_39BE0();
    dword_69CF4 = 27;
  }
  return result;
}
