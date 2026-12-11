// sub_1A350  @0x1A350-0x1A49B
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_1A350(int a1, int a2, int *a3, _DWORD *a4, int a5)
{
  _DWORD *result; // eax
  int i; // [esp+0h] [ebp-8h]
  int v7; // [esp+4h] [ebp-4h]

  result = a4;
  a4[4] = 24;
  for ( i = 1; i <= 8; ++i )
  {
    memset(a1: *a4, a2: 0, a3: &loc_16480);
    a4[6] = 0;
    a4[3] = 40 * i * a5 + 24;
    a4[5] = a1;
    sub_14140(a1: a4, a2: 0);
    a4[3] = (40 * i - 320) * a5 + 24;
    a4[5] = a2;
    sub_14140(a1: a4, a2: 0);
    a4[5] = a3[2];
    a4[6] = *a3;
    sub_14140(a1: a4, a2: 0);
    sub_14540(a1: a3, a2: 0);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: *a4 + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v7 == dword_69D64 )
      ;
    v7 = dword_69D64;
    result = (_DWORD *)i;
  }
  return result;
}
