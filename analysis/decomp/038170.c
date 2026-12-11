// sub_38170  @0x38170-0x3824D
// Hex-Rays decompilation, verbatim.
int __cdecl sub_38170(int a1)
{
  int result; // eax
  int i; // [esp+18h] [ebp-Ch]
  int v3; // [esp+1Ch] [ebp-8h]

  result = sub_2CFA0(a1);
  if ( byte_640E9 == 0 )
  {
    result = *(unsigned __int8 *)(result + 6);
    if ( result == 2 )
    {
      sub_23800(a1: dword_69CF4, a2: 2, a3: 0);
      sub_1FF30(a1: dword_60124, a2: 21, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      byte_640E9 = 1;
      for ( i = 11; ; ++i )
      {
        result = i;
        if ( i > 80 )
          break;
        v3 = sub_2CFA0(a1: i);
        *(_BYTE *)(v3 + 52) &= 0xF0u;
      }
    }
  }
  return result;
}
