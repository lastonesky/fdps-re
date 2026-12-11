// sub_378E0  @0x378E0-0x37A3C
// Hex-Rays decompilation, verbatim.
int sub_378E0()
{
  int result; // eax
  int v1; // eax
  int v3; // [esp+18h] [ebp+14h]
  int i; // [esp+18h] [ebp+14h]

  result = sub_39B80();
  if ( dword_69CE8 > 25 || (result = sub_109B0(a1: 4)) != 0 )
  {
    dword_69DA0 = 2;
  }
  else
  {
    sub_23800(a1: dword_69CF4, a2: 2, a3: 0);
    sub_1FF30(a1: dword_60124, a2: 18, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    sub_20580(a1: 3);
    v1 = sub_1FF30(a1: dword_60124, a2: 19, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    v3 = sub_17980(a1: v1);
    sub_207F0();
    if ( v3 != 0 )
    {
      result = sub_1FF30(a1: dword_60124, a2: 21, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      dword_69DA0 = 2;
    }
    else
    {
      sub_1FF30(a1: dword_60124, a2: 20, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      for ( i = 0; i < 9; ++i )
      {
        if ( i != 4 )
          *(_BYTE *)(sub_2CFA0(a1: i) + 5) = 1;
      }
      result = sub_2CFA0(a1: 52);
      *(_BYTE *)(result + 5) = 1;
      byte_640E8 = 1;
    }
  }
  return result;
}
