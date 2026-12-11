// sub_170B0  @0x170B0-0x17515
// Hex-Rays decompilation, verbatim.
int __usercall sub_170B0@<eax>(int a1@<eax>, int a2, int a3, char a4)
{
  _DWORD v5[15]; // [esp+0h] [ebp-60h]
  int v6; // [esp+3Ch] [ebp-24h]
  int v7; // [esp+40h] [ebp-20h]
  int v8; // [esp+44h] [ebp-1Ch]
  int v9; // [esp+48h] [ebp-18h]
  int v10; // [esp+4Ch] [ebp-14h]
  int v11; // [esp+50h] [ebp-10h]
  int v12; // [esp+54h] [ebp-Ch]
  int v13; // [esp+58h] [ebp-8h]

  v11 = 170;
  v6 = -1;
  qmemcpy(v5, dword_14808, sizeof(v5));
  if ( a4 != 0 && rand(a1) % 200 == 0 )
    v6 = 0;
  while ( 1 )
  {
    v13 = sub_178E0();
    if ( v13 <= 127 )
      break;
    if ( dword_69D64 != dword_63FC0 )
    {
      sub_15BD0();
      v12 = malloc(a1: 86400);
      v7 = malloc(a1: 64000);
      memset(a1: v7, a2: 0, a3: 64000);
      if ( byte_60070 != 0 )
        sub_2F080(a1: 656644, a2: 320, a3: v12 + 8664, a4: 360, a5: 312, a6: 192);
      else
        sub_2BCF0(a1: v12);
      sub_2F080(a1: v12 + 8664, a2: 360, a3: v7 + 1284, a4: 320, a5: 312, a6: 192);
      free(a1: v12);
      v10 = (dword_63FC0 % 16 - (__CFSHL__((dword_63FC0 % 16) >> 31, 2) + 4 * ((dword_63FC0 % 16) >> 31))) >> 2;
      if ( v10 == 3 )
        v10 = 1;
      v8 = malloc(a1: 576);
      sub_2D930(a1: dword_643E0, a2: 3, a3: v8, a4: 24, a5: 0, a6: 0, a7: 0, a8: 0);
      if ( v10 < 0 )
        v10 = 0;
      if ( byte_60070 != 0 )
        a3 = dword_63FB0;
      v9 = dword_60138 + *(_DWORD *)(48 * a3 + dword_60138 + 4 * v10);
      if ( v6 == -1 )
        sub_5664B(a1: v9, a2: v8, a3: 24, a4: 24, a5: 24, a6: 0, a7: 0);
      sub_2F080(a1: v8, a2: 24, a3: a2 + 3361, a4: 320, a5: 24, a6: 24);
      sub_2F080(a1: a2 + 15, a2: 320, a3: v7 + 15, a4: 320, a5: 291, a6: 200);
      if ( v6 == -1 || v6 >= 15 )
      {
        if ( v6 == -1 || v6 >= 25 )
        {
          if ( v6 == -1 || v6 >= 35 )
          {
            if ( v6 == -1 || v6 >= 45 )
            {
              if ( v6 != -1 )
              {
                if ( v11 <= 10 )
                {
                  v6 = -1;
                }
                else
                {
                  v9 = dword_60138 + *(_DWORD *)(48 * a3 + dword_60138 + 4 * v10 + 24);
                  sub_5664B(a1: v9, a2: v7 + 320 * v11 + 161, a3: 24, a4: 24, a5: 320, a6: 0, a7: 0);
                  v11 -= 4;
                }
              }
            }
            else
            {
              v9 = dword_60138 + *(_DWORD *)(48 * a3 + dword_60138 + 4 * v10 + 12);
              sub_5664B(a1: v9, a2: v7 + 54561, a3: 24, a4: 24, a5: 320, a6: 0, a7: 0);
              ++v6;
            }
          }
          else
          {
            v9 = dword_60138 + *(_DWORD *)(48 * a3 + dword_60138 + 4 * v10 + 36);
            sub_5664B(a1: v9, a2: v7 + 54561, a3: 24, a4: 24, a5: 320, a6: 0, a7: 0);
            ++v6;
          }
        }
        else
        {
          sub_5664B(a1: v9, a2: v7 + 54561, a3: 24, a4: 24, a5: 320, a6: 0, a7: 8);
          ++v6;
        }
      }
      else
      {
        sub_5664B(a1: v9, a2: v7 + 320 * v5[v6++] + 161, a3: 24, a4: 24, a5: 320, a6: 0, a7: 8);
      }
      if ( byte_60070 != 0 )
        sub_2F080(a1: v7 + 1284, a2: 320, a3: 656644, a4: 320, a5: 312, a6: 192);
      else
        memmove(a1: 655360, a2: v7, a3: 64000);
      free(a1: v7);
      free(a1: v8);
      dword_63FC0 = dword_69D64;
    }
  }
  return v13;
}
