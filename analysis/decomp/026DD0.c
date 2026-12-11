// sub_26DD0  @0x26DD0-0x26F99
// Hex-Rays decompilation, verbatim.
int __cdecl sub_26DD0(int a1, int a2, const char *a3)
{
  _DWORD v4[5]; // [esp+0h] [ebp-40h] BYREF
  int v5; // [esp+14h] [ebp-2Ch]
  int v6; // [esp+18h] [ebp-28h]
  int v7; // [esp+1Ch] [ebp-24h]
  int v8; // [esp+20h] [ebp-20h]
  int i; // [esp+24h] [ebp-1Ch]
  int v10; // [esp+28h] [ebp-18h]
  int v11; // [esp+2Ch] [ebp-14h]
  int k; // [esp+30h] [ebp-10h]
  bool v13; // [esp+34h] [ebp-Ch]
  int j; // [esp+38h] [ebp-8h]
  unsigned __int8 *v15; // [esp+3Ch] [ebp-4h]

  v4[0] = malloc(a1: 86400);
  v4[1] = 360;
  v4[2] = 240;
  v5 = sub_2A110(a1: aMiscVfs, a2: a3);
  v7 = 0;
  v8 = 0;
  v11 = sub_144D0(a1: v5);
  for ( i = 0; i < v11; ++i )
  {
    for ( j = 0; j < 2; ++j )
    {
      sub_2BCF0(a1: v4[0]);
      v6 = i;
      for ( k = 0; k < a1; ++k )
      {
        v15 = (unsigned __int8 *)sub_2CFA0(a1: *(unsigned __int8 *)(k + a2));
        v4[3] = 24 * *v15 - dword_69CE4 - 24;
        v4[4] = 24 * v15[1] - dword_69CE0 - 30;
        v13 = k == 0 && j == 0;
        sub_14140(a1: v4, a2: v13);
      }
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v4[0] + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
      while ( v10 == dword_69D64 )
        ;
      v10 = dword_69D64;
    }
  }
  free(a1: v4[0]);
  return free(a1: v5);
}
