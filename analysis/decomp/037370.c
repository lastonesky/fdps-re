// sub_37370  @0x37370-0x3749F
// Hex-Rays decompilation, verbatim.
void __cdecl __spoils<> sub_37370(int a1)
{
  int i; // [esp+4h] [ebp-Ch]
  int v2; // [esp+8h] [ebp-8h]

  v2 = 0;
  if ( a1 >= 15 && a1 <= 18 )
  {
    ++byte_640E9;
    sub_1FF30(a1: dword_60124, a2: a1 + 13, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
    for ( i = 15; i <= 18; ++i )
    {
      if ( sub_109B0(a1: i) != 0 )
        ++v2;
    }
    if ( v2 == 3 && (unsigned __int8)byte_640E9 > 1u )
    {
      if ( a1 >= 17 )
        sub_1FF30(a1: dword_60124, a2: 33, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      else
        sub_1FF30(a1: dword_60124, a2: 32, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      if ( byte_640E9 == 2 )
      {
        sub_25CF0(a1: 19, a2: 200);
      }
      else if ( byte_640E9 == 3 )
      {
        sub_25CF0(a1: 19, a2: 218);
      }
      else
      {
        sub_25CF0(a1: 19, a2: 221);
      }
    }
    *(_BYTE *)(sub_2CFA0(a1) + 5) = 1;
  }
}
