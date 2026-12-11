// sub_24D40  @0x24D40-0x24E68
// Hex-Rays decompilation, verbatim.
int __cdecl sub_24D40(int a1)
{
  double v1; // st7
  double v2; // st7
  int i; // [esp+0h] [ebp-24h]
  int v5; // [esp+4h] [ebp-20h]
  int v6; // [esp+8h] [ebp-1Ch]
  int v7; // [esp+Ch] [ebp-18h]
  __int16 v8; // [esp+10h] [ebp-14h]
  int v9; // [esp+18h] [ebp-Ch]
  int v10; // [esp+20h] [ebp-4h]

  v9 = sub_2CFA0(a1);
  v5 = *(__int16 *)(v9 + 55);
  v6 = *(__int16 *)(v9 + 57);
  v7 = *(__int16 *)(v9 + 62);
  if ( *(_BYTE *)(v9 + 36) != 0 )
    v7 += 15;
  v8 = v7;
  for ( i = 0; i < 8; ++i )
  {
    if ( (*(_BYTE *)(v9 + 2 * i + 10) & 0x40) != 0 )
    {
      v10 = sub_18B30(a1: *(unsigned __int8 *)(v9 + 2 * i + 11));
      v5 += *(__int16 *)(v10 + 1);
      v6 += *(__int16 *)(v10 + 5);
      v8 += *(_WORD *)(v10 + 3);
      v7 += *(__int16 *)(v10 + 7);
    }
  }
  if ( *(_BYTE *)(v9 + 34) != 0 )
  {
    v1 = (double)v5 * dbl_61B1C;
    _CHP();
    v5 = (int)v1;
  }
  if ( *(_BYTE *)(v9 + 35) != 0 )
  {
    v2 = (double)v6 * dbl_61B24;
    _CHP();
    v6 = (int)v2;
  }
  *(_WORD *)(v9 + 72) = v5;
  *(_WORD *)(v9 + 74) = v6;
  *(_WORD *)(v9 + 76) = v8;
  *(_WORD *)(v9 + 78) = v7;
  return v7;
}
