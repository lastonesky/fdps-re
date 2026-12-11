// sub_1EDE0  @0x1EDE0-0x1EF0B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1EDE0(int a1, int a2, int a3, char a4)
{
  int result; // eax
  int v5; // [esp+0h] [ebp-20h]
  int v6; // [esp+4h] [ebp-1Ch]
  int v7; // [esp+Ch] [ebp-14h]
  unsigned __int8 *v8; // [esp+18h] [ebp-8h]

  v8 = (unsigned __int8 *)sub_2CFA0(a1: a2);
  v5 = 24 * *v8 - dword_69CE4 + 24;
  v6 = 24 * v8[1] - dword_69CE0 + 18;
  result = 4 * v8[4];
  if ( v6 > 0 && v6 < 216 && v5 > 0 && v5 < 336 )
  {
    v7 = (dword_69CC8 - (__CFSHL__(dword_69CC8 >> 31, 2) + 4 * (dword_69CC8 >> 31))) >> 2;
    if ( v7 == 3 )
      v7 = 1;
    return sub_5664B(
             a1: dword_60138 + *(_DWORD *)(dword_60138 + 4 * (12 * v8[2] + 3 * v8[3] + v7)),
             a2: v5 + a1 + 360 * v6,
             a3: 24,
             a4: 24,
             a5: 360,
             a6: a3,
             a7: a4);
  }
  return result;
}
