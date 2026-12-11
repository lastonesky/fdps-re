// sub_386C0  @0x386C0-0x38793
// Hex-Rays decompilation, verbatim.
int __cdecl sub_386C0(int a1)
{
  int result; // eax
  int v2; // [esp+0h] [ebp-8h]
  int v3; // [esp+4h] [ebp-4h]

  *(_BYTE *)(sub_2CFA0(a1: 32) + 5) = 0;
  sub_1FF30(a1: dword_60124, a2: 26, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  v2 = sub_2CFA0(a1);
  v3 = sub_34290(a1, a2: 186);
  result = *(unsigned __int8 *)(v2 + 8);
  if ( result == 1 && v3 != -1 )
  {
    sub_1FF30(a1: dword_60124, a2: 27, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    sub_25C90(a1, a2: v3);
    result = sub_25CF0(a1, a2: 220);
  }
  dword_69DA0 = 2;
  return result;
}
