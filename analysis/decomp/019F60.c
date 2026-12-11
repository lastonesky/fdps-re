// sub_19F60  @0x19F60-0x1A342
// Hex-Rays decompilation, verbatim.
int __cdecl sub_19F60(int a1, int a2, _DWORD *a3)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // et2
  int v7; // eax
  int v8; // et2
  int v9; // eax
  int v10; // et2
  int v11; // eax
  int v12; // et2
  int v13; // eax
  int v14; // eax
  int v15; // et2
  unsigned __int8 *v17; // [esp+0h] [ebp-50h]
  unsigned __int8 *v18; // [esp+4h] [ebp-4Ch]
  int v19; // [esp+Ch] [ebp-44h]
  int v20; // [esp+10h] [ebp-40h]
  int v21; // [esp+14h] [ebp-3Ch]
  int v22; // [esp+1Ch] [ebp-34h]
  int v23; // [esp+20h] [ebp-30h]
  int v24; // [esp+24h] [ebp-2Ch]
  int v25; // [esp+28h] [ebp-28h]
  int v26; // [esp+2Ch] [ebp-24h]
  int v27; // [esp+34h] [ebp-1Ch]
  int v28; // [esp+38h] [ebp-18h]
  int v29; // [esp+3Ch] [ebp-14h]
  int v30; // [esp+40h] [ebp-10h]
  int v31; // [esp+44h] [ebp-Ch]
  unsigned __int8 v32; // [esp+48h] [ebp-8h]
  unsigned __int8 v33; // [esp+4Ch] [ebp-4h]

  v21 = 0;
  *a3 = 1;
  a3[1] = 0;
  a3[2] = 0;
  a3[3] = 0;
  a3[4] = 0;
  a3[5] = 0;
  v17 = (unsigned __int8 *)sub_2CFA0(a1);
  v18 = (unsigned __int8 *)sub_2CFA0(a1: a2);
  v29 = *(unsigned __int8 *)(sub_18B60(a1: v17[32] + 1) + 8);
  v19 = *((unsigned __int16 *)v17 + 36);
  v20 = *((unsigned __int16 *)v18 + 37);
  v22 = *((unsigned __int16 *)v18 + 32);
  v23 = *((unsigned __int16 *)v18 + 33);
  v24 = *((unsigned __int16 *)v17 + 38);
  v25 = *((unsigned __int16 *)v18 + 39);
  v33 = v17[33];
  v32 = v18[33];
  v3 = sub_25110(a1, a2: 0);
  v30 = sub_251D0(a1, a2: v3);
  v27 = sub_18B30(a1: v30);
  v31 = *(unsigned __int8 *)(v27 + 9);
  v26 = *(unsigned __int8 *)(v27 + 10);
  if ( !sub_12550(a1) )
  {
    sub_2B790(a1: *v17, a2: v17[1]);
    v19 += v19 * dword_60040[(unsigned __int8)byte_69D09] / 100;
  }
  v4 = sub_12550(a1: a2);
  if ( v4 == 0 )
  {
    sub_2B790(a1: *v18, a2: v18[1]);
    v4 = v20 * dword_60058[(unsigned __int8)byte_69D09] / 100;
    v20 += v4;
  }
  switch ( v31 )
  {
    case 3:
      v4 = v26;
      v29 += v26;
      break;
    case 4:
      v5 = rand(a1: v4);
      v6 = v5 % 100;
      v4 = v5 / 100;
      if ( v6 < v26 )
      {
        v4 = sub_29050(a1: a2);
        if ( v4 == 0 )
        {
          v7 = rand(a1: 0);
          v8 = v7 % 4;
          v4 = v7 / 4;
          v18[37] = v8 + 2;
        }
      }
      break;
    case 1:
      v9 = rand(a1: v4);
      v10 = v9 % 100;
      v4 = v9 / 100;
      if ( v10 < v26 )
      {
        v4 = sub_29050(a1: a2);
        if ( v4 == 0 )
        {
          v11 = rand(a1: 0);
          v12 = v11 % 2;
          v4 = v11 / 2;
          v18[38] = v12 + 2;
        }
      }
      break;
    default:
      break;
  }
  v13 = rand(a1: v4);
  v15 = v13 % 100;
  v14 = v13 / 100;
  if ( v15 < v24 - v25 )
  {
    *a3 = 0;
    if ( rand(a1: v14) % 100 < v29 )
    {
      v20 /= 2;
      a3[1] = 1;
    }
    v21 = 9 * (v19 - v20) / 10;
    if ( v21 < 0 )
      v21 = 0;
    if ( v21 / 9 != 0 )
      v21 += rand(a1: v21 / 9) % (v21 / 9);
    v22 -= v21;
    if ( v22 < 0 )
      v22 = 0;
  }
  if ( v17[6] == 2 && v18[6] == 0 )
  {
    v28 = sub_18B00(a1: v18[7] - 60);
    if ( v17[7] > 0xAu )
      v33 += 30;
    dword_69CEC = *(unsigned __int8 *)(v28 + 9) * (unsigned int)v32 / (__int64)v33;
    if ( v22 != 0 )
      dword_69CEC = v21 * dword_69CEC / v23;
  }
  a3[5] = v21;
  return v21;
}
