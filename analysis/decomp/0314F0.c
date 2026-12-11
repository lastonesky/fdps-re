// sub_314F0  @0x314F0-0x31681
// Hex-Rays decompilation, verbatim.
int __cdecl sub_314F0(int a1, int a2, int a3, char a4)
{
  _DWORD v5[9]; // [esp+0h] [ebp-3Ch]
  int i; // [esp+24h] [ebp-18h]
  int v7; // [esp+28h] [ebp-14h]
  int v8; // [esp+2Ch] [ebp-10h]
  int v9; // [esp+30h] [ebp-Ch]
  int v10; // [esp+34h] [ebp-8h]
  int v11; // [esp+38h] [ebp-4h]

  qmemcpy(v5, dword_30DB0, sizeof(v5));
  for ( i = 0; i < 9; ++i )
  {
    if ( a4 != 0 )
      v10 = i;
    else
      v10 = 8 - i;
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    v9 = 3 * (v10 - 8);
    sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: v9, a5: v9, a6: v9);
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    v7 = 4
       * (a2 - ((v10 * (a2 - 159) - (__CFSHL__((v10 * (a2 - 159)) >> 31, 3) + 8 * ((v10 * (a2 - 159)) >> 31))) >> 3));
    v8 = 4 * (a3 - ((v10 * (a3 - 99) - (__CFSHL__((v10 * (a3 - 99)) >> 31, 3) + 8 * ((v10 * (a3 - 99)) >> 31))) >> 3));
    if ( v10 == 8 )
      memmove(a1: 655360, a2: a1, a3: 64000);
    else
      sub_31690(a1: 655360, a2: a1, a3: v5[v10], a4: 0.0, a5: v7, a6: v8, a7: 0.0);
    while ( v11 == dword_69D64 )
      ;
    v11 = dword_69D64;
  }
  if ( a4 == 0 )
    memset(a1: 655360, a2: 0, a3: 64000);
  return sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
}
