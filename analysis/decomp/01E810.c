// sub_1E810  @0x1E810-0x1EA47
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1E810(int a1)
{
  _DWORD v2[13]; // [esp+0h] [ebp-64h]
  _DWORD v3[3]; // [esp+34h] [ebp-30h] BYREF
  int v4; // [esp+40h] [ebp-24h]
  int v5; // [esp+44h] [ebp-20h]
  int v6; // [esp+48h] [ebp-1Ch]
  int v7; // [esp+4Ch] [ebp-18h]
  int v8; // [esp+50h] [ebp-14h]
  int v9; // [esp+54h] [ebp-10h]
  int v10; // [esp+58h] [ebp-Ch]
  int v11; // [esp+5Ch] [ebp-8h]
  int i; // [esp+60h] [ebp-4h]

  qmemcpy(v2, dword_1C250, sizeof(v2));
  v11 = malloc(a1: 86400);
  v3[1] = 360;
  v3[2] = 240;
  v5 = 92;
  v6 = sub_2A210(a1: aTurnSaf);
  v8 = 0;
  v9 = 0;
  v3[0] = v11;
  for ( i = 0; i < 13; ++i )
  {
    sub_2F080(a1: a1 + 1284, a2: 320, a3: v11 + 8664, a4: 360, a5: 312, a6: 192);
    v4 = v2[i] + 20;
    v7 = 0;
    sub_14140(a1: v3, a2: 1);
    v4 = 300 - v2[i];
    sub_1EA50(a1: v3);
    sub_2F080(a1: v11 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v10 == dword_69D64 )
      ;
    v10 = dword_69D64;
  }
  j___delay(a1: 500);
  for ( i = 10; i >= 0; --i )
  {
    sub_2F080(a1: a1 + 1284, a2: 320, a3: v11 + 8664, a4: 360, a5: 312, a6: 192);
    v4 = v2[i] + 20;
    v7 = 0;
    sub_14140(a1: v3, a2: 1);
    v4 = 300 - v2[i];
    sub_1EA50(a1: v3);
    sub_2F080(a1: v11 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v10 == dword_69D64 )
      ;
    v10 = dword_69D64;
  }
  return free(a1: v11);
}
