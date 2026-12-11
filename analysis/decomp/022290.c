// sub_22290  @0x22290-0x223DA
// Hex-Rays decompilation, verbatim.
int __cdecl sub_22290(int a1)
{
  _DWORD v2[9]; // [esp+0h] [ebp-38h] BYREF
  int v3; // [esp+24h] [ebp-14h]
  int j; // [esp+28h] [ebp-10h]
  int v5; // [esp+2Ch] [ebp-Ch]
  int v6; // [esp+30h] [ebp-8h]
  int i; // [esp+34h] [ebp-4h]

  v2[0] = malloc(a1: 86400);
  v2[1] = 360;
  v2[2] = 240;
  v2[3] = 24;
  v2[4] = 24;
  v2[5] = a1;
  v2[7] = 0;
  v2[8] = 0;
  v3 = sub_144D0(a1);
  for ( i = 0; i < v3; ++i )
  {
    v2[6] = i;
    v6 = sub_140E0(a1, a2: i);
    for ( j = 0; *(__int16 *)(v6 + 2) > j; ++j )
    {
      sub_2BCF0(a1: v2[0]);
      sub_14140(a1: v2, a2: 1);
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v2[0] + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
      while ( v5 == dword_69D64 )
        ;
      v5 = dword_69D64;
    }
  }
  return free(a1: v2[0]);
}
