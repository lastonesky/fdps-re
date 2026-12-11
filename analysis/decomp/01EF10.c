// sub_1EF10  @0x1EF10-0x1F30B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1EF10(int a1, int a2)
{
  _DWORD v3[5]; // [esp+78h] [ebp-64h] BYREF
  int v4; // [esp+8Ch] [ebp-50h]
  int v5; // [esp+90h] [ebp-4Ch]
  int v6; // [esp+94h] [ebp-48h]
  int v7; // [esp+98h] [ebp-44h]
  _DWORD v8[2]; // [esp+9Ch] [ebp-40h] BYREF
  _DWORD v9[2]; // [esp+A4h] [ebp-38h] BYREF
  unsigned __int8 *v10; // [esp+ACh] [ebp-30h]
  int v11; // [esp+B0h] [ebp-2Ch]
  int v12; // [esp+B4h] [ebp-28h]
  int i; // [esp+B8h] [ebp-24h]
  int v14; // [esp+BCh] [ebp-20h]
  int v15; // [esp+C0h] [ebp-1Ch]
  int v16; // [esp+C4h] [ebp-18h]
  int v17; // [esp+C8h] [ebp-14h]
  int v18; // [esp+CCh] [ebp-10h]
  int v19; // [esp+D0h] [ebp-Ch]
  int v20; // [esp+D4h] [ebp-8h]
  int v21; // [esp+D8h] [ebp-4h] BYREF

  sub_1D5A0(a1: v8, a2);
  if ( sub_137E0(a1, a2) == 1 )
    sub_1D5A0(a1: v9, a2: a1);
  else
    v9[0] = -1;
  v10 = (unsigned __int8 *)sub_2CFA0(a1);
  v15 = *((__int16 *)v10 + 32);
  v16 = *((__int16 *)v10 + 33);
  if ( v10[6] != 0 )
    v19 = 1;
  else
    v19 = 2;
  v10 = (unsigned __int8 *)sub_2CFA0(a1: a2);
  v17 = *((__int16 *)v10 + 32);
  v18 = *((__int16 *)v10 + 33);
  if ( v10[6] != 0 )
    v20 = 1;
  else
    v20 = 2;
  v3[3] = 24 * *v10 - dword_69CE4;
  v3[4] = 24 * v10[1] - dword_69CE0 - 6;
  v3[0] = malloc(a1: 86400);
  v3[1] = 360;
  v3[2] = 240;
  v4 = sub_39A60(a1: dword_643BC, a2: aEasyaniSaf, a3: &v21);
  v6 = 0;
  v7 = 0;
  v21 = sub_144D0(a1: v4);
  v11 = v9[0] + v3[0] + 360 * (v9[1] + 24) + 24;
  v12 = v8[0] + v3[0] + 360 * (v8[1] + 24) + 24;
  for ( i = 0; i < v21; ++i )
  {
    v5 = i;
    sub_2BCF0(a1: v3[0]);
    if ( v9[0] != -1 )
    {
      if ( v16 > 0 )
        sub_1CAD0(a1: v11, a2: 360, a3: v19, a4: (v16 + 41 * v15 - 1) / v16, a5: 0, a6: 15);
      else
        sub_1CAD0(a1: v11, a2: 360, a3: v19, a4: 0, a5: 0, a6: 15);
    }
    if ( v18 > 0 )
      sub_1CAD0(a1: v12, a2: 360, a3: v20, a4: (v18 + 41 * v17 - 1) / v18, a5: 0, a6: 15);
    else
      sub_1CAD0(a1: v12, a2: 360, a3: v20, a4: 0, a5: 0, a6: 15);
    sub_14140(a1: v3, a2: 1);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v3[0] + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v14 == dword_69D64 )
      ;
    v14 = dword_69D64;
  }
  return free(a1: v3[0]);
}
