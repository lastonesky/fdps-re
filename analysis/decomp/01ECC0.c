// sub_1ECC0  @0x1ECC0-0x1EDDD
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1ECC0(int a1, int a2)
{
  _DWORD v3[9]; // [esp+0h] [ebp-38h] BYREF
  int v4[3]; // [esp+24h] [ebp-14h] BYREF
  int v5; // [esp+30h] [ebp-8h]
  int v6; // [esp+34h] [ebp-4h]

  v6 = 0;
  v3[0] = malloc(a1: &loc_16480);
  v3[1] = 368;
  v3[2] = 248;
  v3[3] = 24;
  v3[4] = 24;
  v3[5] = a1;
  v3[7] = 0;
  v3[8] = 0;
  v4[2] = a1;
  sub_14540(a1: v4, a2: 1);
  while ( v6 == 0 )
  {
    sub_2F080(a1: a2, a2: 320, a3: v3[0] + 8856, a4: 368, a5: 320, a6: 200);
    v3[6] = v4[0];
    sub_14140(a1: v3, a2: 1);
    sub_2F080(a1: v3[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v5 == dword_69D64 )
      ;
    v5 = dword_69D64;
    v6 = sub_14540(a1: v4, a2: 0);
  }
  return free(a1: v3[0]);
}
