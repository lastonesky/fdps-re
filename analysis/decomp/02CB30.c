// sub_2CB30  @0x2CB30-0x2CF94
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2CB30(int a1, int a2)
{
  int result; // eax
  int *v3; // [esp+Ch] [ebp-40h] BYREF
  int v4; // [esp+10h] [ebp-3Ch]
  char *v5; // [esp+14h] [ebp-38h]
  int v6; // [esp+18h] [ebp-34h]
  int v7; // [esp+1Ch] [ebp-30h]
  unsigned __int8 *v8; // [esp+20h] [ebp-2Ch]
  int v9; // [esp+24h] [ebp-28h]
  int v10; // [esp+28h] [ebp-24h]
  int v11; // [esp+2Ch] [ebp-20h]
  int v12; // [esp+30h] [ebp-1Ch]
  int v13; // [esp+34h] [ebp-18h]
  int v14; // [esp+38h] [ebp-14h]
  int v15; // [esp+3Ch] [ebp-10h]
  int v16; // [esp+40h] [ebp-Ch]
  int v17; // [esp+44h] [ebp-8h]
  int v18; // [esp+48h] [ebp-4h]

  v7 = 0;
  v15 = 0;
  v3 = dword_653F0;
  v5 = byte_643F0;
  if ( dword_69D64 != dword_69D18 )
  {
    dword_69D18 = dword_69D64;
    dword_69CC8 = (dword_69CC8 + 1) % 16;
    dword_69D1C = (dword_69D1C + 1) % 25;
    if ( dword_69D1C == 0 )
      ++dword_60168;
  }
  v8 = (unsigned __int8 *)(80 * a1 + dword_69CD8);
  v14 = v8[7];
  v18 = 24 * *v8;
  result = 24 * v8[1];
  v10 = result;
  if ( v14 != 128 )
  {
    v11 = v8[2];
    v16 = v8[3];
    v13 = v8[4];
    result = v8[5];
    v17 = result;
    if ( (result & 1) == 0 )
    {
      if ( v16 != 0 )
      {
        if ( v16 == 1 )
        {
          v7 = -4;
        }
        else if ( v16 == 2 )
        {
          v15 = -4;
        }
        else
        {
          v7 = 4;
        }
      }
      else
      {
        v15 = 4;
      }
      v18 += v13 * v7;
      v10 += v13 * v15 - 6;
      v12 = (dword_69CC8 - (__CFSHL__(dword_69CC8 >> 31, 2) + 4 * (dword_69CC8 >> 31))) >> 2;
      if ( v12 == 3 )
        v12 = 1;
      if ( v8[38] != 0 )
      {
        v12 = 0;
        v18 += dword_69CC8 % 2;
      }
      result = dword_69CE4 - 24;
      if ( dword_69CE4 - 24 < v18 )
      {
        result = dword_69CE4 + 312;
        if ( dword_69CE4 + 312 > v18 )
        {
          v9 = v18 + a2 + 360 * (v10 - dword_69CE0 + 24) - dword_69CE4 + 24;
          if ( byte_6014C != 0 )
          {
            result = dword_69CE0 - 26;
            if ( dword_69CE0 - 26 < v10 )
            {
              result = dword_69CE0 + 190;
              if ( dword_69CE0 + 190 > v10
                && v14 != 142
                && v14 != 105
                && v14 != 106
                && (v14 < 36 || v14 > 39)
                && (v14 < 60 || v14 > 62) )
              {
                v4 = 10;
                v8 = (unsigned __int8 *)(dword_643E0 + *(_DWORD *)(dword_643E0 + 4 * v12 + 15));
                if ( (v17 & 0x80) != 0 )
                  return sub_5664B(
                           a1: dword_643E0 + *(_DWORD *)(dword_643E0 + 19),
                           a2: v9 + 720,
                           a3: 24,
                           a4: 24,
                           a5: 360,
                           a6: (int)&v3,
                           a7: 9);
                else
                  return sub_5664B(a1: (int)v8, a2: v9 + 720, a3: 24, a4: 24, a5: 360, a6: (int)&v3, a7: 9);
              }
            }
          }
          else
          {
            result = dword_69CE0 - 24;
            if ( dword_69CE0 - 24 < v10 )
            {
              result = dword_69CE0 + 192;
              if ( dword_69CE0 + 192 > v10 )
              {
                v11 = 3 * v16 + 12 * v11;
                v8 = (unsigned __int8 *)(dword_60138 + *(_DWORD *)(dword_60138 + 4 * (v12 + v11)));
                if ( (v17 & 0x80) != 0 )
                {
                  v4 = 8;
                  v6 = 0;
                  v8 = (unsigned __int8 *)(dword_60138 + *(_DWORD *)(dword_60138 + 4 * v11 + 4));
                  sub_5664B(a1: (int)v8, a2: v9, a3: 24, a4: 24, a5: 360, a6: (int)&v3, a7: 11);
                }
                else if ( v14 == 105 || v14 == 106 || v14 >= 36 && v14 <= 39 )
                {
                  v4 = 7;
                  sub_5664B(a1: (int)v8, a2: v9, a3: 24, a4: 24, a5: 360, a6: (int)&v3, a7: 9);
                }
                else
                {
                  sub_5664B(a1: (int)v8, a2: v9, a3: 24, a4: 24, a5: 360, a6: 0, a7: 0);
                }
                result = sub_2CA60(a1, a2: dword_60168);
                v11 = result;
                if ( result != -1 )
                  return sub_5664B(
                           a1: dword_643D8 + *(_DWORD *)(dword_643D8 + 4 * v11 + 15),
                           a2: v9 + 4680,
                           a3: 24,
                           a4: 11,
                           a5: 360,
                           a6: 0,
                           a7: 0);
              }
            }
          }
        }
      }
    }
  }
  return result;
}
