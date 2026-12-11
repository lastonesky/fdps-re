// sub_1C4F0  @0x1C4F0-0x1CA6A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1C4F0(int a1, int a2)
{
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // et2
  int v6; // eax
  int v7; // et2
  int v8; // eax
  int v9; // eax
  int v10; // et2
  int v12; // [esp+0h] [ebp-54h]
  int v13; // [esp+4h] [ebp-50h]
  int v14; // [esp+8h] [ebp-4Ch]
  int v15; // [esp+10h] [ebp-44h]
  int v16; // [esp+14h] [ebp-40h]
  int v17; // [esp+18h] [ebp-3Ch]
  int v18; // [esp+1Ch] [ebp-38h]
  unsigned __int8 *v19; // [esp+20h] [ebp-34h]
  unsigned __int8 *v20; // [esp+24h] [ebp-30h]
  int v21; // [esp+28h] [ebp-2Ch]
  int v22; // [esp+2Ch] [ebp-28h]
  int v23; // [esp+30h] [ebp-24h]
  int v24; // [esp+34h] [ebp-20h]
  int v25; // [esp+38h] [ebp-1Ch]
  int v26; // [esp+3Ch] [ebp-18h]
  unsigned __int8 *v27; // [esp+48h] [ebp-Ch]
  unsigned __int8 v28; // [esp+4Ch] [ebp-8h]
  unsigned __int8 v29; // [esp+50h] [ebp-4h]

  v14 = 0;
  byte_64010 = 1;
  v19 = (unsigned __int8 *)sub_2CFA0(a1);
  v20 = (unsigned __int8 *)sub_2CFA0(a1: a2);
  v12 = *((__int16 *)v19 + 36);
  v13 = *((__int16 *)v20 + 37);
  v15 = *((__int16 *)v20 + 32);
  v16 = *((__int16 *)v20 + 33);
  v17 = *((__int16 *)v19 + 38);
  v18 = *((__int16 *)v20 + 39);
  v27 = (unsigned __int8 *)(sub_18B60(a1: v19[32] + 1) + 8);
  v28 = v19[33];
  v29 = v20[33];
  v2 = sub_25110(a1, a2: 0);
  v24 = sub_251D0(a1, a2: v2);
  v21 = sub_18B30(a1: v24);
  v25 = *(unsigned __int8 *)(v21 + 9);
  v26 = *(unsigned __int8 *)(v21 + 10);
  if ( !sub_12550(a1) )
  {
    sub_2B790(a1: *v19, a2: v19[1]);
    v12 += v12 * dword_60040[(unsigned __int8)byte_69D09] / 100;
  }
  if ( !sub_12550(a1: a2) )
  {
    sub_2B790(a1: *v20, a2: v20[1]);
    v13 += v13 * dword_60058[(unsigned __int8)byte_69D09] / 100;
  }
  v3 = *v27;
  v23 = v3;
  switch ( v25 )
  {
    case 3:
      v3 = v26;
      v23 += v26;
      break;
    case 4:
      v4 = rand(a1: v3);
      v5 = v4 % 100;
      v3 = v4 / 100;
      if ( v5 < v26 )
      {
        v3 = v20[32];
        if ( v3 != 25 )
        {
          v20[37] = rand(a1: v3) % 4 + 2;
          sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: -64, a5: 64, a6: -64);
          j___delay(a1: 20);
          sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
          j___delay(a1: 40);
          sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: -64, a5: 64, a6: -64);
          j___delay(a1: 20);
          sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
          v3 = j___delay(a1: 40);
        }
      }
      break;
    case 1:
      v6 = rand(a1: v3);
      v7 = v6 % 100;
      v3 = v6 / 100;
      if ( v7 < v26 )
      {
        v3 = v20[32];
        if ( v3 != 25 )
        {
          v20[38] = rand(a1: v3) % 2 + 2;
          sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: -64, a5: 64, a6: -64);
          j___delay(a1: 20);
          sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
          j___delay(a1: 40);
          sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: -64, a5: 64, a6: -64);
          j___delay(a1: 20);
          sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
          v3 = j___delay(a1: 40);
        }
      }
      break;
    default:
      break;
  }
  v8 = rand(a1: v3);
  v10 = v8 % 100;
  v9 = v8 / 100;
  if ( v10 < v17 - v18 )
  {
    byte_64010 = 0;
    if ( rand(a1: v9) % 100 < v23 )
    {
      sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 63, a5: 63, a6: 63);
      j___delay(a1: 20);
      sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
      j___delay(a1: 40);
      sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 63, a5: 63, a6: 63);
      j___delay(a1: 20);
      sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
      v13 /= 2;
    }
    v14 = 9 * (v12 - v13) / 10;
    if ( v14 < 0 )
      v14 = 0;
    if ( v14 / 9 != 0 )
      v14 += rand(a1: v14 / 9) % (v14 / 9);
    v15 -= v14;
    if ( v15 < 0 )
      v15 = 0;
  }
  *((_WORD *)v20 + 32) = v15;
  if ( v19[6] == 2 && v20[7] >= 0x3Cu )
  {
    v22 = sub_18B00(a1: v20[7] - 60);
    if ( v19[7] > 0xAu )
      v28 += 30;
    dword_69CEC = *(unsigned __int8 *)(v22 + 9) * (unsigned int)v29 / (__int64)v28;
    if ( v15 != 0 )
      dword_69CEC = v14 * dword_69CEC / v16;
  }
  return v15;
}
