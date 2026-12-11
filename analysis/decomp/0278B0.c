// sub_278B0  @0x278B0-0x27BE2
// Hex-Rays decompilation, verbatim.
int __cdecl sub_278B0(int a1, int a2, int a3, int a4, int a5)
{
  _BYTE v6[40]; // [esp+0h] [ebp-54h] BYREF
  int v7; // [esp+28h] [ebp-2Ch]
  int v8; // [esp+2Ch] [ebp-28h]
  int v9; // [esp+30h] [ebp-24h]
  int v10; // [esp+34h] [ebp-20h]
  int v11; // [esp+38h] [ebp-1Ch]
  int v12; // [esp+3Ch] [ebp-18h]
  int v13; // [esp+40h] [ebp-14h]
  int v14; // [esp+44h] [ebp-10h]
  int v15; // [esp+48h] [ebp-Ch]
  int v16; // [esp+4Ch] [ebp-8h]

  v16 = sub_27810(a1: a3, a2: (int)v6);
  while ( 1 )
  {
    v13 = sub_178E0();
    if ( v13 <= 127 )
      break;
    if ( dword_69D64 != dword_64390 )
    {
      sub_15BD0();
      v15 = ((dword_64390 - (__CFSHL__(dword_64390 >> 31, 3) + 8 * (dword_64390 >> 31))) >> 3) & 1;
      sub_2F080(a1: a2, a2: 151, a3: a1 + 15192, a4: 320, a5: 151, a6: 149);
      sub_276C0(a1: a3, a2: a4, a3: a5, a4: a1 + 15192, a5: 320);
      if ( a4 != 0 )
        sub_15B80(a1: a1 + 15900, a2: 320, a3: v15 + 68);
      if ( a4 + 8 < v16 )
        sub_15B80(a1: a1 + 61340, a2: 320, a3: v15 + 70);
      v7 = malloc(a1: 86400);
      v8 = malloc(a1: 64000);
      if ( byte_60070 != 0 )
      {
        sub_2F080(a1: dword_63FB4 + 1284, a2: 320, a3: v7 + 8664, a4: 360, a5: 312, a6: 192);
        memmove(a1: v8, a2: dword_63FB4, a3: 64000);
      }
      else
      {
        sub_2BCF0(a1: v7);
        memset(a1: v8, a2: 0, a3: 64000);
        sub_2F080(a1: v7 + 8664, a2: 360, a3: v8 + 1284, a4: 320, a5: 312, a6: 192);
      }
      free(a1: v7);
      v12 = (dword_64390 % 16 - (__CFSHL__((dword_64390 % 16) >> 31, 2) + 4 * ((dword_64390 % 16) >> 31))) >> 2;
      if ( v12 == 3 )
        v12 = 1;
      v9 = malloc(a1: 576);
      sub_2D930(a1: dword_643E0, a2: 3, a3: v9, a4: 24, a5: 0, a6: 0, a7: 0, a8: 0);
      if ( v12 < 0 )
        v12 = 0;
      v11 = sub_2CFA0(a1: a3);
      if ( byte_60070 != 0 )
        v14 = a3;
      else
        v14 = *(unsigned __int8 *)(v11 + 2);
      v10 = dword_60138 + *(_DWORD *)(48 * v14 + dword_60138 + 4 * v12);
      sub_5664B(a1: v10, a2: v9, a3: 24, a4: 24, a5: 24, a6: 0, a7: 0);
      sub_2F080(a1: v9, a2: 24, a3: a1 + 3361, a4: 320, a5: 24, a6: 24);
      sub_2F080(a1: a1 + 15, a2: 320, a3: v8 + 15, a4: 320, a5: 291, a6: 200);
      memmove(a1: 655360, a2: v8, a3: 64000);
      free(a1: v8);
      free(a1: v9);
      dword_64390 = dword_69D64;
    }
  }
  return v13;
}
