// sub_1DD00  @0x1DD00-0x1E339
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1DD00(int a1)
{
  int result; // eax
  int v2; // eax
  int v3; // [esp+0h] [ebp-48h]
  int v4; // [esp+4h] [ebp-44h]
  unsigned __int8 *v5; // [esp+4h] [ebp-44h]
  int v6; // [esp+8h] [ebp-40h]
  int v7; // [esp+Ch] [ebp-3Ch]
  int v8; // [esp+Ch] [ebp-3Ch]
  int v9; // [esp+14h] [ebp-34h]
  int v10; // [esp+14h] [ebp-34h]
  int v11; // [esp+18h] [ebp-30h]
  int v12; // [esp+1Ch] [ebp-2Ch]
  int v13; // [esp+20h] [ebp-28h]
  int v14; // [esp+24h] [ebp-24h]
  int v15; // [esp+24h] [ebp-24h]
  int v16; // [esp+28h] [ebp-20h]
  int v17; // [esp+2Ch] [ebp-1Ch]
  int v18; // [esp+30h] [ebp-18h]
  int v19; // [esp+34h] [ebp-14h]
  int v20; // [esp+38h] [ebp-10h]
  int v21; // [esp+3Ch] [ebp-Ch]
  int i; // [esp+40h] [ebp-8h]
  int j; // [esp+40h] [ebp-8h]
  int v24; // [esp+40h] [ebp-8h]
  int v25; // [esp+44h] [ebp-4h]
  int k; // [esp+44h] [ebp-4h]

  v4 = sub_2CFA0(a1);
  v14 = *(unsigned __int8 *)(v4 + 33);
  result = *(unsigned __int8 *)(v4 + 7);
  v16 = result;
  if ( dword_69CEC != 0 )
  {
    result = sub_109B0(a1);
    if ( result == 0 )
    {
      if ( v16 == 9 )
      {
        if ( v14 == 99 )
          return result;
      }
      else if ( v14 == 40 )
      {
        return result;
      }
      dword_69CD0 = 0;
      sub_2D7E0(a1);
      if ( dword_69CEC > 99 )
        dword_69CEC = 99;
      v5 = (unsigned __int8 *)sub_2CFA0(a1);
      v3 = sub_18AD0(a1: v5[7]);
      v20 = v5[60] + dword_69CEC;
      v18 = 24 * *v5 - dword_69CE4 + 24;
      v19 = 24 * v5[1] - dword_69CE0 + 32;
      v9 = malloc(a1: 320);
      memset(a1: v9, a2: 0, a3: 320);
      sub_2D930(a1: dword_643C4, a2: 35, a3: v9, a4: 40, a5: 0, a6: 0, a7: 0, a8: 0);
      sub_17520(a1: v9 + 18, a2: 40, a3: dword_69CEC, a4: 0, a5: 0);
      for ( i = 6; i < 36; i += 2 )
      {
        v25 = i;
        if ( i > 24 )
          v25 = 24;
        v7 = malloc(a1: 86400);
        sub_2BCF0(a1: v7);
        sub_300F0(
          a1: v9,
          a2: 40,
          a3: v18 + v7 + 360 * (v19 - v25),
          a4: 360,
          a5: v18 + v7 + 360 * (v19 - v25),
          a6: 360,
          a7: 40,
          a8: 8,
          a9: &dword_653F0,
          a10: &byte_643F0,
          a11: v25 / 3 + 8);
        while ( (inp(a1: 986) & 8) == 0 )
          ;
        while ( (inp(a1: 986) & 8) != 0 )
          ;
        sub_2F080(a1: v7 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
        while ( v21 == dword_69D64 )
          ;
        v21 = dword_69D64;
        free(a1: v7);
      }
      free(a1: v9);
      if ( v20 >= 100 )
      {
        v11 = sub_2A110(a1: aMiscVfs, a2: aLevupWav);
        v17 = sub_30790(a1: v11, a2: 1, a3: -1, a4: -1);
        sub_56523();
        ++v5[33];
        v10 = malloc(a1: 10824);
        sub_2D930(a1: dword_643A0, a2: 0, a3: v10, a4: 164, a5: 0, a6: 0, a7: 0, a8: 0);
        v12 = *(unsigned __int8 *)(v3 + 10);
        if ( v12 != 255 )
        {
          v6 = sub_18BF0(a1: v12);
          for ( j = 0; j < 6; ++j )
          {
            if ( v5[33] == *(_BYTE *)(2 * j + v6) )
            {
              v13 = *(unsigned __int8 *)(2 * j + v6 + 1);
              sub_1FF30(a1: dword_643D0, a2: v13 + 446, a3: v10 + 7452, a4: 164, a5: 208, a6: 0, a7: 109);
              sub_28280(a1, a2: v13);
            }
          }
        }
        LOBYTE(v20) = v20 - 100;
        v15 = v5[33];
        sub_17520(a1: v10 + 2662, a2: 164, a3: v15, a4: 0, a5: 0);
        sub_1E340(a1: v5 + 55, a2: v3, a3: v10 + 2771);
        sub_1E340(a1: v5 + 57, a2: v3 + 2, a3: v10 + 4247);
        sub_1E340(a1: v5 + 62, a2: v3 + 4, a3: v10 + 5723);
        sub_1E340(a1: v5 + 66, a2: v3 + 6, a3: v10 + 4302);
        sub_1E340(a1: v5 + 70, a2: v3 + 8, a3: v10 + 5778);
        v2 = sub_24D40(a1);
        for ( k = 250; k != 0; --k )
        {
          if ( (unsigned __int8)sub_5652E(a1: v2) <= 0x7Fu )
            break;
          v8 = malloc(a1: 86400);
          sub_2BCF0(a1: v8);
          sub_2F080(a1: v10, a2: 164, a3: v8 + 31778, a4: 360, a5: 164, a6: 66);
          v24 = (v21 % 16 - (__CFSHL__((v21 % 16) >> 31, 2) + 4 * ((v21 % 16) >> 31))) >> 2;
          if ( v24 == 3 )
            v24 = 1;
          sub_5664B(
            a1: dword_60138 + *(_DWORD *)(48 * v5[2] + dword_60138 + 4 * v24),
            a2: v8 + 36528,
            a3: 24,
            a4: 24,
            a5: 360,
            a6: 0,
            a7: 0);
          while ( (inp(a1: 986) & 8) == 0 )
            ;
          while ( (inp(a1: 986) & 8) != 0 )
            ;
          sub_2F080(a1: v8 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
          while ( v21 == dword_69D64 )
            ;
          v21 = dword_69D64;
          v2 = free(a1: v8);
        }
        if ( v16 == 9 && v15 == 99 )
        {
          LOBYTE(v20) = 0;
        }
        else if ( v15 == 40 )
        {
          LOBYTE(v20) = 0;
        }
        free(a1: v10);
        while ( sub_304D0(a1: v17) != 0 )
          ;
        free(a1: v11);
      }
      v5[60] = v20;
      dword_69CEC = 0;
      dword_69CD0 = 1;
      return sub_56523();
    }
  }
  return result;
}
