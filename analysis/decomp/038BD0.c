// sub_38BD0  @0x38BD0-0x38D40
// Hex-Rays decompilation, verbatim.
int __cdecl sub_38BD0(int a1)
{
  int result; // eax
  int v2; // [esp+10h] [ebp-18h]
  int k; // [esp+18h] [ebp-10h]
  int v4; // [esp+1Ch] [ebp-Ch]
  int i; // [esp+24h] [ebp-4h]
  int j; // [esp+24h] [ebp-4h]

  result = sub_2CFA0(a1);
  if ( byte_640E8 == 0 )
  {
    result = *(unsigned __int8 *)(result + 6);
    if ( result == 2 )
    {
      sub_1FF30(a1: dword_60124, a2: 18, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 1, a3: 0);
      dword_69CD0 = 0;
      sub_2D550(a1: 0, a2: 0);
      for ( i = 0; i < 12; ++i )
        sub_2BC40();
      sub_2D550(a1: 480, a2: 264);
      for ( j = 0; j < 12; ++j )
        sub_2BC40();
      dword_69CD0 = 1;
      sub_1FF30(a1: dword_60124, a2: 19, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      v2 = dword_60150 - 1;
      for ( k = 12; ; ++k )
      {
        result = k;
        if ( k > v2 )
          break;
        v4 = sub_2CFA0(a1: k);
        *(_BYTE *)(v4 + 52) = *(_BYTE *)(v4 + 52) & 0xF0 | 0xB;
      }
      byte_640E8 = 1;
    }
  }
  return result;
}
