// sub_1F310  @0x1F310-0x1F4E0
// Hex-Rays decompilation, verbatim.
void sub_1F310()
{
  _BYTE v0[28]; // [esp+0h] [ebp-38h]
  unsigned __int8 *v1; // [esp+1Ch] [ebp-1Ch]
  int v2; // [esp+20h] [ebp-18h]
  int v3; // [esp+24h] [ebp-14h]
  int i; // [esp+28h] [ebp-10h]
  int j; // [esp+2Ch] [ebp-Ch]
  int v6; // [esp+30h] [ebp-8h]
  int v7; // [esp+34h] [ebp-4h]

  qmemcpy(v0, dword_1C284, 24);
  v0[24] = 15;
  if ( dword_64378 != 0 )
  {
    for ( i = 0; i < 22; ++i )
    {
      v3 = malloc(a1: 86400);
      sub_2BCF0(a1: v3);
      for ( j = 0; j < dword_64378; ++j )
      {
        if ( (unsigned __int8)byte_642B0[j] != 255 )
        {
          v1 = (unsigned __int8 *)sub_2CFA0(a1: (unsigned __int8)byte_641E8[j]);
          v2 = *v1;
          v7 = v1[1];
          sub_2D930(
            a1: dword_643DC,
            a2: (unsigned __int8)byte_642B0[j],
            a3: v3,
            a4: 360,
            a5: 24 * v2 - dword_69CE4 + (unsigned __int8)byte_64120[j] + 24,
            a6: (unsigned __int8)v0[i + j % 4] + 24 * v7 - dword_69CE0 + 21,
            a7: 0,
            a8: 0);
        }
      }
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v3 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
      while ( v6 == dword_69D64 )
        ;
      v6 = dword_69D64;
      free(a1: v3);
    }
    j___delay(a1: 500);
    dword_64378 = 0;
  }
}
