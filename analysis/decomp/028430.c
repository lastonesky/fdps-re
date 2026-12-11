// sub_28430  @0x28430-0x28531
// Hex-Rays decompilation, verbatim.
int __cdecl sub_28430(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-20h]
  int v4; // [esp+8h] [ebp-18h]
  int v5; // [esp+8h] [ebp-18h]
  int v6; // [esp+Ch] [ebp-14h]
  int v7; // [esp+18h] [ebp-8h]
  int v8; // [esp+38h] [ebp+18h]

  v3 = sub_2CFA0(a1);
  v4 = *(unsigned __int16 *)(v3 + 64);
  v6 = *(unsigned __int16 *)(v3 + 66);
  v7 = a2 * (rand(a1: 9 * a2 / 10) % 100) / 1000 + 9 * a2 / 10;
  v5 = v4 - v7;
  if ( v5 < 0 )
    v5 = 0;
  *(_WORD *)(v3 + 64) = v5;
  if ( *(_BYTE *)(v3 + 6) == 0 )
  {
    v8 = *(unsigned __int8 *)(v3 + 33) * *(unsigned __int8 *)(sub_18B00(a1: *(unsigned __int8 *)(v3 + 7) - 60) + 9);
    if ( v5 != 0 )
      v8 = v7 * v8 / v6;
    dword_69CEC += v8;
  }
  return v7;
}
