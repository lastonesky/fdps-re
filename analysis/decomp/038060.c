// sub_38060  @0x38060-0x380EE
// Hex-Rays decompilation, verbatim.
int __cdecl sub_38060(int a1)
{
  int result; // eax
  int v2; // [esp+0h] [ebp-4h]

  result = sub_34290(a1, a2: 160);
  v2 = result;
  if ( a1 == 0 && dword_69CE8 <= 20 && result != -1 )
  {
    sub_1FF30(a1: dword_60124, a2: 19, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    sub_25C90(a1: 0, a2: v2);
    sub_25CF0(a1: 0, a2: 161);
    return sub_24D40(a1: 0);
  }
  return result;
}
