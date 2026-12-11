// sub_38F00  @0x38F00-0x38F9D
// Hex-Rays decompilation, verbatim.
int sub_38F00()
{
  int result; // eax
  int i; // [esp+18h] [ebp-8h]
  int v2; // [esp+1Ch] [ebp-4h]

  sub_1FF30(a1: dword_60124, a2: 22, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
  for ( i = 26; ; ++i )
  {
    result = i;
    if ( i > 45 )
      break;
    v2 = sub_2CFA0(a1: i);
    *(_BYTE *)(v2 + 52) &= 0xF0u;
  }
  return result;
}
