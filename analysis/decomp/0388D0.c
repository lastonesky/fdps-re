// sub_388D0  @0x388D0-0x38A2F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_388D0(int a1)
{
  int result; // eax
  int i; // [esp+4h] [ebp-4h]
  int j; // [esp+4h] [ebp-4h]

  result = sub_2CFA0(a1);
  if ( byte_640E8 == 0 )
  {
    result = *(unsigned __int8 *)(result + 8);
    if ( result == 7 )
    {
      result = sub_25210(a1);
      if ( result != 8 )
      {
        sub_1FF30(a1: dword_60124, a2: 23, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
        sub_23800(a1: dword_69CF4, a2: 10, a3: 0);
        dword_69CD0 = 0;
        sub_2D550(a1: 672, a2: 0);
        for ( i = 0; i < 12; ++i )
          sub_2BC40();
        dword_69CD0 = 1;
        sub_1FF30(a1: dword_60124, a2: 24, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
        *(_BYTE *)(sub_2CFA0(a1: dword_60150 - 1) + 5) = 1;
        for ( j = 0; j < 12; ++j )
          sub_2BC40();
        sub_1FF30(a1: dword_60124, a2: 25, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
        result = sub_25CF0(a1, a2: 177);
        byte_640E8 = 1;
      }
    }
  }
  return result;
}
