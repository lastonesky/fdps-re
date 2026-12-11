// sub_329B0  @0x329B0-0x32E43
// Hex-Rays decompilation, verbatim.
int __cdecl sub_329B0(int a1)
{
  int v1; // eax
  int v3; // [esp+0h] [ebp-2Ch]
  int i; // [esp+8h] [ebp-24h]
  int j; // [esp+8h] [ebp-24h]
  int k; // [esp+8h] [ebp-24h]
  int m; // [esp+8h] [ebp-24h]
  int n; // [esp+8h] [ebp-24h]
  int v9; // [esp+Ch] [ebp-20h]
  int v10; // [esp+10h] [ebp-1Ch]
  int v11; // [esp+24h] [ebp-8h]

  v10 = 0;
  v1 = *(unsigned __int8 *)sub_18B30(a1);
  if ( v1 == 0 || v1 > 39 )
    return sub_33440(a1: v1);
  while ( v10 == 0 )
  {
    sub_309C0();
    v9 = sub_178E0();
    if ( v9 == 1 || v9 == 83 )
    {
      v10 = -1;
    }
    else if ( v9 == 28 || v9 == 57 )
    {
      if ( dword_69CF4 < 23 || dword_601B4 != 3 )
        v10 = 1;
    }
    else if ( v9 == 77 && dword_64114 - 1 > dword_601B4 )
    {
      sub_2A1C0(a1: (int)&a1beepWav[1]);
      if ( dword_601B0 + 3 <= ++dword_601B4 )
      {
        for ( i = 1; i < 8; ++i )
          sub_32E50(
            a1: v3,
            a2: 101 * (dword_601B4 % 3) + 5,
            a3: 67 * (dword_601B0 / 3) + ((67 * i - (__CFSHL__((67 * i) >> 31, 3) + 8 * ((67 * i) >> 31))) >> 3),
            a4: dword_601B0);
        dword_601B0 += 3;
      }
    }
    else if ( v9 == 75 && dword_601B4 > 0 )
    {
      sub_2A1C0(a1: (int)&a1beepWav[1]);
      if ( --dword_601B4 < dword_601B0 )
      {
        for ( j = 1; j < 8; ++j )
          sub_32E50(
            a1: v3,
            a2: 101 * (dword_601B4 % 3) + 5,
            a3: 67 * (dword_601B0 / 3) - ((67 * j - (__CFSHL__((67 * j) >> 31, 3) + 8 * ((67 * j) >> 31))) >> 3),
            a4: dword_601B0);
        dword_601B0 -= 3;
      }
    }
    else if ( v9 == 72 && dword_601B4 > 2 )
    {
      sub_2A1C0(a1: (int)&a1beepWav[1]);
      for ( k = 1; k < 8; ++k )
        sub_32E50(
          a1: v3,
          a2: 101 * (dword_601B4 % 3) + 5,
          a3: 67 * (dword_601B0 / 3) - ((67 * k - (__CFSHL__((67 * k) >> 31, 3) + 8 * ((67 * k) >> 31))) >> 3),
          a4: dword_601B0);
      dword_601B4 -= 3;
      dword_601B0 -= 3;
    }
    else if ( v9 == 80 && dword_64114 - 3 > dword_601B4 )
    {
      sub_2A1C0(a1: (int)&a1beepWav[1]);
      for ( m = 1; m < 8; ++m )
        sub_32E50(
          a1: v3,
          a2: 101 * (dword_601B4 % 3) + 5,
          a3: 67 * (dword_601B0 / 3) + ((67 * m - (__CFSHL__((67 * m) >> 31, 3) + 8 * ((67 * m) >> 31))) >> 3),
          a4: dword_601B0);
      dword_601B4 += 3;
      dword_601B0 += 3;
    }
    v3 = malloc(a1: 104520);
    memset(a1: v3, a2: 0, a3: 104520);
    for ( n = 0; n < dword_64114; ++n )
      sub_32FA0(a1: 101 * (n % 3) + 9 + v3 + 312 * (67 * (n / 3) + 12), a2: 312, a3: n, a4: a1);
    sub_32E50(a1: v3, a2: 101 * (dword_601B4 % 3) + 5, a3: 67 * (dword_601B0 / 3), a4: dword_601B0);
    free(a1: v3);
    while ( v11 == dword_69D64 )
      ;
    v11 = dword_69D64;
  }
  if ( v10 <= 0 )
    return -1;
  else
    return dword_601B4;
}
