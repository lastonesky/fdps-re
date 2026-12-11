// sub_132B0  @0x132B0-0x13412
// Hex-Rays decompilation, verbatim.
int __cdecl sub_132B0(int a1, int a2, int a3)
{
  int i; // [esp+0h] [ebp-28h]
  int j; // [esp+0h] [ebp-28h]
  int v6; // [esp+4h] [ebp-24h]
  int v7; // [esp+8h] [ebp-20h]
  int v8; // [esp+Ch] [ebp-1Ch]
  int v9; // [esp+10h] [ebp-18h]
  int v10; // [esp+14h] [ebp-14h]
  int v11; // [esp+14h] [ebp-14h]
  int v12; // [esp+18h] [ebp-10h]
  int v13; // [esp+1Ch] [ebp-Ch]
  int v14; // [esp+20h] [ebp-8h]

  v9 = 0;
  v7 = sub_18B30(a1);
  v6 = *(__int16 *)(v7 + 14);
  v14 = *(unsigned __int8 *)(v7 + 13);
  if ( v14 == 11 )
  {
    for ( i = 0; i < a2; ++i )
    {
      v8 = sub_2CFA0(a1: *(unsigned __int8 *)(i + a3));
      v12 = *(__int16 *)(v8 + 64);
      v13 = *(__int16 *)(v8 + 66);
      if ( v13 / 3 < v12 )
      {
        if ( v13 / 2 < v12 )
          v10 = 0;
        else
          v10 = 3;
      }
      else
      {
        v10 = 8;
      }
      if ( (*(_BYTE *)(v8 + 52) & 0x80) != 0 )
        v10 *= 3;
      v9 += v10;
    }
  }
  else if ( v14 == 30 )
  {
    for ( j = 0; j < a2; ++j )
    {
      if ( *(unsigned __int16 *)(sub_2CFA0(a1: *(unsigned __int8 *)(j + a3)) + 64) <= v6 )
        v11 = 18;
      else
        v11 = 8;
      v9 += v11;
    }
  }
  return v9;
}
