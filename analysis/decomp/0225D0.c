// sub_225D0  @0x225D0-0x22714
// Hex-Rays decompilation, verbatim.
int sub_225D0()
{
  int v0; // eax
  int v1; // eax
  int v3; // [esp+0h] [ebp-Ch]
  int v4; // [esp+4h] [ebp-8h]
  int v5; // [esp+4h] [ebp-8h]

  v3 = 3;
  sub_20580(a1: 122);
  v0 = sub_1FF30(a1: dword_60124, a2: 16, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
  v4 = sub_17980(a1: v0);
  sub_207F0();
  if ( v4 != 0 )
  {
    sub_20580(a1: 122);
    v1 = sub_1FF30(a1: dword_60124, a2: 19, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    v5 = sub_17980(a1: v1);
    sub_207F0();
    if ( v5 != 0 )
    {
      sub_1FF30(a1: dword_60124, a2: 21, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    }
    else
    {
      sub_1FF30(a1: dword_60124, a2: 20, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      v3 = 2;
    }
  }
  else
  {
    sub_1FF30(a1: dword_60124, a2: 17, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    v3 = 1;
  }
  sub_1FF30(a1: dword_60124, a2: 18, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  return v3;
}
