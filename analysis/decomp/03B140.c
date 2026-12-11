// sub_3B140  @0x3B140-0x3B36C
// Hex-Rays decompilation, verbatim.
void sub_3B140()
{
  int v0; // eax
  int v1; // [esp+0h] [ebp-Ch]
  int v2; // [esp+0h] [ebp-Ch]
  int i; // [esp+4h] [ebp-8h]
  int v4; // [esp+8h] [ebp-4h]

  if ( byte_640E9 != 0 )
  {
    if ( sub_109B0(a1: 4) != 0 || sub_109B0(a1: 82) != 0 )
    {
      if ( sub_109B0(a1: 82) != 0 )
      {
        sub_1FF30(a1: dword_60124, a2: 25, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
        v1 = sub_34290(a1: 4, a2: 166);
        if ( v1 != -1 )
          sub_25C90(a1: 4, a2: v1);
        sub_25CF0(a1: 4, a2: 167);
      }
      else
      {
        sub_1FF30(a1: dword_60124, a2: 26, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      }
      dword_69DA0 = 2;
    }
  }
  else
  {
    sub_3A050();
  }
  if ( dword_69CE8 <= 25
    && dword_69DA0 == 2
    && byte_640E9 == 0
    && sub_109B0(a1: 4) == 0
    && sub_34290(a1: 4, a2: 166) != -1 )
  {
    sub_23800(a1: dword_69CF4, a2: 7, a3: 0);
    sub_1FF30(a1: dword_60124, a2: 21, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    sub_20580(a1: 35);
    v0 = sub_1FF30(a1: dword_60124, a2: 22, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    v2 = sub_17980(a1: v0);
    sub_207F0();
    if ( v2 != 0 )
    {
      sub_1FF30(a1: dword_60124, a2: 24, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    }
    else
    {
      sub_1FF30(a1: dword_60124, a2: 23, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      for ( i = 0; dword_60150 - 1 > i; ++i )
      {
        v4 = sub_2CFA0(a1: i);
        if ( i != 4 )
          *(_BYTE *)(v4 + 5) = 1;
      }
      dword_69DA0 = 0;
    }
    byte_640E9 = 1;
  }
}
