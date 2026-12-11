// sub_25D70  @0x25D70-0x25FAE
// Hex-Rays decompilation, verbatim.
int __cdecl sub_25D70(int a1)
{
  int v2; // [esp+8h] [ebp-30h]
  int v3; // [esp+18h] [ebp-20h]
  int v4; // [esp+1Ch] [ebp-1Ch]
  int i; // [esp+20h] [ebp-18h]
  int v6; // [esp+24h] [ebp-14h] BYREF
  int v7; // [esp+28h] [ebp-10h]
  int v8; // [esp+2Ch] [ebp-Ch]
  int v9; // [esp+30h] [ebp-8h]
  int v10; // [esp+34h] [ebp-4h]

  v6 = 0;
  v7 = sub_16830();
  v9 = malloc(a1: 64000);
  memmove(a1: v9, a2: 655360, a3: 64000);
  v8 = malloc(a1: 22499);
  v10 = malloc(a1: 10625);
  sub_2F080(a1: v7 + 15192, a2: 320, a3: v8, a4: 151, a5: 151, a6: 149);
  sub_2F080(a1: v7 + 35539, a2: 320, a3: v10, a4: 125, a5: 125, a6: 85);
  sub_162F0(a1, a2: v7);
  sub_24E70(a1, a2: 0, a3: v7 + 15192, a4: 320);
  sub_2A1C0(a1: aOpwin1Wav_0);
  for ( i = 0; i < 9; ++i )
    sub_16E70(a1: v9, a2: v7, a3: i);
  while ( 1 )
  {
    v3 = sub_25AF0(a1, a2: 0, a3: v7, a4: v8, a5: &v6);
    v2 = v6;
    v4 = *(unsigned __int8 *)(2 * v2 + sub_2CFA0(a1) + 11);
    if ( v3 == -1 || sub_25210(a1) == 0 )
      break;
    if ( sub_25FB0(a1, a2: v4) != 0 )
    {
      sub_2A1C0(a1: aEquipWav);
      sub_26040(a1, a2: v6);
      sub_24D40(a1);
      sub_2F080(a1: v10, a2: 125, a3: v7 + 35539, a4: 320, a5: 125, a6: 85);
      sub_162F0(a1, a2: v7);
    }
  }
  sub_168D0(a1: v7, a2: v9);
  free(a1: v7);
  free(a1: v8);
  free(a1: v10);
  return free(a1: v9);
}
