// sub_2C0C0  @0x2C0C0-0x2C424
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2C0C0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  int result; // eax
  int *v9; // [esp+0h] [ebp-64h] BYREF
  int v10; // [esp+4h] [ebp-60h]
  char *v11; // [esp+8h] [ebp-5Ch]
  int v12; // [esp+Ch] [ebp-58h]
  _DWORD v13[3]; // [esp+10h] [ebp-54h]
  __int16 v14; // [esp+1Ch] [ebp-48h]
  int j; // [esp+20h] [ebp-44h]
  int v16; // [esp+24h] [ebp-40h]
  int v17; // [esp+28h] [ebp-3Ch]
  int v18; // [esp+2Ch] [ebp-38h]
  int v19; // [esp+30h] [ebp-34h]
  int v20; // [esp+34h] [ebp-30h]
  int v21; // [esp+38h] [ebp-2Ch]
  int v22; // [esp+3Ch] [ebp-28h]
  int v23; // [esp+40h] [ebp-24h]
  int v24; // [esp+44h] [ebp-20h]
  int v25; // [esp+48h] [ebp-1Ch]
  int v26; // [esp+4Ch] [ebp-18h]
  int v27; // [esp+50h] [ebp-14h]
  int i; // [esp+54h] [ebp-10h]
  char v29; // [esp+58h] [ebp-Ch]
  char v30; // [esp+5Ch] [ebp-8h]
  char v31; // [esp+60h] [ebp-4h]
  int v32; // [esp+90h] [ebp+2Ch]

  v13[0] = 84148994;
  v13[1] = dword_2B010[1];
  v13[2] = dword_2B010[2];
  v14 = 514;
  v32 = a7 + 17;
  dword_6015C = (dword_6015C + 1) % 56;
  v9 = dword_653F0;
  v11 = byte_643F0;
  v12 = dword_60154;
  if ( dword_60164 == 0 )
    dword_60164 = dword_69D64;
  if ( (unsigned int)(dword_69D64 - dword_60164) > 3 )
  {
    LOBYTE(dword_60160) = dword_60160 ^ 1;
    dword_60164 = dword_69D64;
  }
  v20 = *(__int16 *)(a2 + 7);
  v21 = *(__int16 *)(a2 + 9);
  v16 = a5 / 24;
  v23 = a5 % 24;
  v17 = a6 / 24;
  result = a6 / 24;
  v24 = a6 % 24;
  if ( a5 < 0 )
  {
    result = v16--;
    v23 += 24;
  }
  if ( a6 < 0 )
  {
    result = v17--;
    v24 += 24;
  }
  for ( i = 0; i < 9; ++i )
  {
    v25 = a1 + 360 * (24 * i + 24 - v24) + 24 - v23;
    for ( j = 0; j < 14; ++j )
    {
      v19 = v17 + i;
      v18 = v16 + j;
      if ( v16 + j < 0 || v18 >= v20 )
      {
        v18 %= v20;
        if ( v18 < 0 )
          v18 += v20;
      }
      if ( v19 < 0 || v19 >= v21 )
      {
        v19 %= v21;
        if ( v19 < 0 )
          v19 += v21;
      }
      v27 = 2 * (v18 + v20 * v19);
      v22 = *(__int16 *)(v27 + a2 + 11);
      if ( a8 != 0 )
      {
        v30 = *(_BYTE *)(v32 + 4 * v22);
        v31 = v30 & 7;
        if ( (v30 & 7) == 1 )
        {
          v22 += dword_60160;
        }
        else if ( v31 == 2 )
        {
          v22 += 96 * (((unsigned int)dword_69D64 >> 2) & 3);
        }
        v26 = *(_DWORD *)(4 * v22 + a3 + 15) + a3;
        if ( v30 < 0 )
        {
          v10 = *(unsigned __int8 *)(4 * v22 + v32 + 1);
          sub_5664B(a1: v26, a2: v25 + 24 * j, a3: 24, a4: 24, a5: 360, a6: (int)&v9, a7: 9);
        }
        else if ( *(unsigned __int8 *)(v27 + a4 + 5) == 255 )
        {
          sub_5664B(a1: v26, a2: v25 + 24 * j, a3: 24, a4: 24, a5: 360, a6: 0, a7: 0);
        }
        else
        {
          v10 = *((unsigned __int8 *)v13
                + ((dword_6015C - (__CFSHL__(dword_6015C >> 31, 2) + 4 * (dword_6015C >> 31))) >> 2));
          if ( a8 == 1 )
            v29 = 10;
          else
            v29 = 9;
          sub_5664B(a1: v26, a2: v25 + 24 * j, a3: 24, a4: 24, a5: 360, a6: (int)&v9, a7: v29);
        }
      }
      else
      {
        v26 = *(_DWORD *)(4 * v22 + a3 + 15) + a3;
        sub_5664B(a1: v26, a2: v25 + 24 * j, a3: 24, a4: 24, a5: 360, a6: 0, a7: 0);
      }
    }
    result = i;
  }
  return result;
}
