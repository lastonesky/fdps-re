// sub_38FA0  @0x38FA0-0x3911A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_38FA0(int a1)
{
  int result; // eax
  int j; // [esp+18h] [ebp-Ch]
  int v3; // [esp+1Ch] [ebp-8h]
  int i; // [esp+38h] [ebp+14h]

  result = sub_2CFA0(a1);
  if ( byte_640E8 == 0 )
  {
    result = *(unsigned __int8 *)(result + 6);
    if ( result == 2 )
    {
      sub_23800(a1: dword_69CF4, a2: 2, a3: 0);
      sub_1FF30(a1: dword_60124, a2: 10, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      dword_69CD0 = 0;
      sub_2D550(a1: 240, a2: 888);
      for ( i = 0; i < 12; ++i )
        sub_2BC40();
      dword_69CD0 = 1;
      sub_1FF30(a1: dword_60124, a2: 11, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 3, a3: 0);
      sub_1FF30(a1: dword_60124, a2: 12, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      for ( j = 12; ; ++j )
      {
        result = j;
        if ( j > 79 )
          break;
        v3 = sub_2CFA0(a1: j);
        *(_BYTE *)(v3 + 52) &= 0xF0u;
      }
      byte_640E8 = 1;
    }
  }
  return result;
}
