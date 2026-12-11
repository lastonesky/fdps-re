// sub_15850  @0x15850-0x15B76
// Hex-Rays decompilation, verbatim.
int __cdecl sub_15850(int a1, int a2, int a3, int a4)
{
  double v4; // st7
  _DWORD v6[3]; // [esp+48h] [ebp-40h]
  int v7; // [esp+54h] [ebp-34h]
  _DWORD v8[3]; // [esp+58h] [ebp-30h]
  int v9; // [esp+64h] [ebp-24h]
  int v10; // [esp+68h] [ebp-20h]
  int v11; // [esp+6Ch] [ebp-1Ch]
  int v12; // [esp+70h] [ebp-18h]
  int v13; // [esp+74h] [ebp-14h]
  int v14; // [esp+78h] [ebp-10h]
  int v15; // [esp+7Ch] [ebp-Ch]
  int i; // [esp+80h] [ebp-8h]
  int v17; // [esp+84h] [ebp-4h]

  v17 = 1032194698;
  v11 = malloc(a1: 86400);
  v12 = sub_2D830();
  v4 = (double)a3 * 0.06544979f;
  cos(a1: v4);
  _CHP();
  v13 = (int)v4;
  sin(a1: v4);
  _CHP();
  v14 = (int)v4;
  v9 = dword_69CD4 - dword_69CE4 + (int)v4;
  v7 = dword_69CCC - dword_69CE0 + (int)v4;
  v8[0] = dword_69CD4 - dword_69CE4 - (int)v4;
  v6[0] = dword_69CCC - dword_69CE0 - (int)v4;
  v8[1] = v8[0];
  v6[1] = v7;
  v8[2] = v9;
  v6[2] = v6[0];
  sub_2BCF0(a1: v11);
  for ( i = 0; i < 4; ++i )
  {
    if ( (int)v8[i] >= -24 && (int)v8[i] < 335 && (int)v6[i] >= -24 && (int)v6[i] < 215 )
    {
      if ( a4 == i )
        v15 = 26;
      else
        v15 = 27;
      v10 = v11 + 360 * (v6[i] + 24) + 24 + v8[i];
      sub_5664B(
        a1: dword_643C4 + *(_DWORD *)(dword_643C4 + 4 * (*(_DWORD *)(4 * i + a2) + v15) + 15),
        a2: v10,
        a3: 25,
        a4: 22,
        a5: 360,
        a6: 0,
        a7: 0);
      v15 = 36 * *(_DWORD *)(a2 + 4 * i) + *(_DWORD *)(a1 + 4 * i);
      sub_5664B(
        a1: dword_643C4 + *(_DWORD *)(dword_643C4 + 4 * v15 + 15),
        a2: v10,
        a3: 25,
        a4: 22,
        a5: 360,
        a6: 0,
        a7: 0);
    }
  }
  if ( v12 != -1 )
    sub_2CB30(a1: v12, a2: v11, a3: 0);
  j___delay(a1: 2);
  sub_2F080(a1: v11 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
  return free(a1: v11);
}
