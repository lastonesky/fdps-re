// sub_27040  @0x27040-0x2714A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_27040(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-20h]
  int v4; // [esp+4h] [ebp-1Ch]
  int v5; // [esp+4h] [ebp-1Ch]
  int v6; // [esp+8h] [ebp-18h]
  int v7; // [esp+Ch] [ebp-14h]
  int v8; // [esp+10h] [ebp-10h]
  int v9; // [esp+14h] [ebp-Ch]
  int v10; // [esp+18h] [ebp-8h]

  v3 = sub_2CFA0(a1);
  v4 = *(__int16 *)(v3 + 64);
  v6 = *(__int16 *)(v3 + 66);
  v7 = 9 * a2 / 10;
  v8 = a2 * (rand(a1: v7) % 100) / 1000;
  v5 = v8 + v7 + v4;
  if ( v5 > v6 )
    v5 = v6;
  v9 = v5 - *(__int16 *)(v3 + 64);
  *(_WORD *)(v3 + 64) = v5;
  v10 = *(unsigned __int8 *)(v3 + 33);
  if ( *(unsigned __int8 *)(v3 + 7) >= 0xFu && *(unsigned __int8 *)(v3 + 7) < 0x22u )
    v10 += 30;
  if ( *(unsigned __int8 *)(v3 + 7) < 0x3Cu )
    dword_69CEC += v9 * 25 * v10 / v6;
  return v8 + v7;
}
