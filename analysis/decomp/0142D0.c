// sub_142D0  @0x142D0-0x144C1
// Hex-Rays decompilation, verbatim.
void __cdecl sub_142D0(int a1, int a2)
{
  int v2; // [esp+8h] [ebp-Ch]
  int v3; // [esp+Ch] [ebp-8h]
  int i; // [esp+10h] [ebp-4h]

  if ( byte_69D71 != 0 && byte_69D70 != 0 && a2 >= 0 && *(unsigned __int16 *)(a1 + 42) > a2 && byte_69D71 != 0 )
  {
    for ( i = 0; i < 8 && sub_3F26E(a1: dword_69D30[i]) == 4; ++i )
      ;
    if ( i != 8 )
    {
      v2 = *(_DWORD *)(4 * a2 + *(_DWORD *)(a1 + 44) + a1) + a1;
      if ( *(_BYTE *)v2 == 1 && *(_BYTE *)(v2 + 1) == 8 )
      {
        v3 = 0;
      }
      else if ( *(_BYTE *)v2 == 1 && *(_BYTE *)(v2 + 1) == 16 )
      {
        v3 = 1;
      }
      else if ( *(_BYTE *)v2 == 2 && *(_BYTE *)(v2 + 1) == 8 )
      {
        v3 = 2;
      }
      else
      {
        v3 = 3;
      }
      sub_3EC6B(a1: dword_69D30[i]);
      sub_3EDDE(a1: dword_69D30[i], a2: v2 + 8, a3: *(_DWORD *)(v2 + 4));
      sub_3EE60(a1: dword_69D30[i], a2: v3, a3: 2);
      sub_3F1F8(a1: dword_69D30[i], a2: 1);
      sub_3F096(a1: dword_69D30[i], a2: *(unsigned __int16 *)(v2 + 2));
      sub_3EEE2(a1: dword_69D30[i]);
    }
  }
}
