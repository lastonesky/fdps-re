// sub_38DD0  @0x38DD0-0x38EFB
// Hex-Rays decompilation, verbatim.
int __cdecl sub_38DD0(int a1)
{
  int result; // eax
  int v2; // eax
  int v3; // [esp+4h] [ebp-4h]

  result = *(unsigned __int8 *)(sub_2CFA0(a1) + 8);
  if ( result == 5 && dword_643B8 >= 30000 && byte_640E9 == 0 )
  {
    result = sub_25210(a1);
    if ( result != 8 )
    {
      sub_1FF30(a1: dword_60124, a2: 21, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_20580(a1: 119);
      v2 = sub_1FF30(a1: dword_60124, a2: 22, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      v3 = sub_17980(a1: v2);
      sub_207F0();
      if ( v3 != 0 )
      {
        result = sub_1FF30(a1: dword_60124, a2: 24, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      }
      else
      {
        sub_1FF30(a1: dword_60124, a2: 23, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
        result = sub_25CF0(a1, a2: 74);
        dword_643B8 -= 30000;
      }
      byte_640E9 = 1;
    }
  }
  return result;
}
