// sub_1C370  @0x1C370-0x1C4EE
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1C370(int a1, int a2, _DWORD *a3)
{
  int v3; // eax
  int v5; // [esp+4h] [ebp-28h]
  int v6; // [esp+8h] [ebp-24h]
  int v7; // [esp+Ch] [ebp-20h]
  int v8; // [esp+10h] [ebp-1Ch]
  int v9; // [esp+18h] [ebp-14h]
  int v10; // [esp+1Ch] [ebp-10h]
  int v11; // [esp+20h] [ebp-Ch]
  int v12; // [esp+24h] [ebp-8h]

  v9 = 1;
  v5 = sub_2CFA0(a1: a2);
  if ( *(_BYTE *)(v5 + 6) != 0 )
    v12 = 1;
  else
    v12 = 2;
  v3 = sub_25110(a1, a2: 0);
  v11 = sub_251D0(a1, a2: v3);
  v10 = *(unsigned __int8 *)(sub_18B30(a1: v11) + 9);
  if ( rand(a1: v10) % 100 < 3 )
    v9 = 2;
  if ( v10 == 2 )
    v9 = 2;
  do
  {
    if ( --v9 == -1 )
      break;
    v7 = *(__int16 *)(v5 + 66);
    v8 = (v7 + 41 * *(__int16 *)(v5 + 64) - 1) / v7;
    sub_1EF10(a1, a2);
    v6 = sub_1C4F0(a1, a2);
    while ( v8 >= (v7 + 41 * v6 - 1) / v7 )
    {
      sub_1CAD0(a1: *a3 + 320 * (a3[1] + 4) + 655360 + 4, a2: 320, a3: v12, a4: v8, a5: 0, a6: 0);
      j___delay(a1: 8);
      --v8;
    }
  }
  while ( v6 != 0 );
  return v6;
}
