// sub_282F0  @0x282F0-0x28423
// Hex-Rays decompilation, verbatim.
int __cdecl sub_282F0(int a1, int a2, int a3)
{
  int v4; // [esp+0h] [ebp-30h]
  __int16 *v5; // [esp+4h] [ebp-2Ch]
  int v6; // [esp+10h] [ebp-20h]
  int v7; // [esp+14h] [ebp-1Ch]
  int v8; // [esp+1Ch] [ebp-14h]
  int v9; // [esp+20h] [ebp-10h]

  v4 = sub_2CFA0(a1: a2);
  v8 = *(unsigned __int8 *)(sub_18B60(a1: *(unsigned __int8 *)(v4 + 32) + 1) + 9);
  v5 = (__int16 *)sub_18BC0(a1: a3);
  v9 = *v5;
  if ( v9 < 0 )
  {
    v6 = -v9 * *(__int16 *)(sub_2CFA0(a1) + 72) / 100 - *(__int16 *)(v4 + 74);
    if ( v6 < 0 )
      v6 = 0;
  }
  else
  {
    v6 = v8 * v9 / 100;
  }
  v7 = *((unsigned __int8 *)v5 + 2);
  if ( rand(a1: v7) % 100 >= v7 )
    return 0;
  if ( (a3 == 10 || a3 == 11) && sub_12550(a1: a2) )
    return 0;
  return sub_28430(a1: a2, a2: v6);
}
