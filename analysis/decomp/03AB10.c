// sub_3AB10  @0x3AB10-0x3ABE1
// Hex-Rays decompilation, verbatim.
int sub_3AB10()
{
  int result; // eax
  int v1; // [esp+0h] [ebp-14h]
  int i; // [esp+4h] [ebp-10h]
  int v3; // [esp+8h] [ebp-Ch]
  char v4; // [esp+Ch] [ebp-8h]
  char v5; // [esp+10h] [ebp-4h]

  v4 = 0;
  v5 = 0;
  v1 = sub_34290(a1: 0, a2: 169);
  if ( v1 != -1 )
  {
    for ( i = 0; i < 9; ++i )
    {
      v3 = sub_2CFA0(a1: i);
      if ( *(_BYTE *)(v3 + 7) != *(_BYTE *)(v3 + 8) )
        v4 = 1;
    }
    if ( v4 == 0 )
    {
      sub_25C90(a1: 0, a2: v1);
      sub_25CF0(a1: 0, a2: 219);
      v5 = 1;
    }
  }
  sub_39B80();
  sub_23950();
  if ( v5 != 0 )
    sub_21620(a1: (int)&aDawin171Dat[2], a2: &aDawin171Dat[2]);
  else
    sub_21620(a1: (int)aWin17Dat, a2: aWin17Dat);
  result = sub_39BE0();
  dword_69CF4 = 18;
  return result;
}
