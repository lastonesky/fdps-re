// sub_20A40  @0x20A40-0x20C2A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_20A40(int a1, int a2, int a3)
{
  int v4; // [esp+4h] [ebp-30h]
  int v5; // [esp+4h] [ebp-30h]
  int v6; // [esp+8h] [ebp-2Ch]
  int v7; // [esp+8h] [ebp-2Ch]
  int v8; // [esp+Ch] [ebp-28h]
  int i; // [esp+10h] [ebp-24h]
  int v10; // [esp+24h] [ebp-10h]
  int v11; // [esp+28h] [ebp-Ch]
  int v12; // [esp+30h] [ebp-4h]

  v4 = 24 * a1;
  v6 = 24 * a2;
  if ( a1 == -1 )
  {
    sub_20580(a1: a3);
  }
  else
  {
    dword_69CD0 = 0;
    sub_2D550(a1: v4, a2: v6);
    dword_69CD0 = 1;
    v5 = v4 - dword_69CE4;
    v7 = v6 - dword_69CE0;
    for ( i = 0; i <= 6; ++i )
    {
      v12 = malloc(a1: 86400);
      sub_2BCF0(a1: v12);
      v10 = 302 * i / 6;
      if ( v10 == 0 )
        v10 = 4;
      v11 = 73 * i / 6;
      if ( v11 == 0 )
        v11 = 2;
      sub_2D930(
        a1: dword_643B4,
        a2: 0,
        a3: v12,
        a4: 360,
        a5: i * (9 - v5) / 6 + v5 + 20,
        a6: i * (120 - v7) / 6 + v7 + 20,
        a7: (v11 << 16) + v10,
        a8: 4);
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v12 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
      while ( v8 == dword_69D64 )
        ;
      v8 = dword_69D64;
      free(a1: v12);
    }
  }
  return sub_177C0(a1: 684172, a2: 320, a3);
}
