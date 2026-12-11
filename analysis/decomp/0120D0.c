// sub_120D0  @0x120D0-0x1222C
// Hex-Rays decompilation, verbatim.
int __cdecl sub_120D0(int a1)
{
  int v2; // [esp+0h] [ebp-18h]
  int v3; // [esp+4h] [ebp-14h]
  int v4; // [esp+8h] [ebp-10h]
  int v5; // [esp+8h] [ebp-10h]
  int v6; // [esp+Ch] [ebp-Ch]

  v2 = sub_2CFA0(a1);
  v4 = *(__int16 *)(v2 + 64);
  v6 = *(__int16 *)(v2 + 66);
  if ( v4 == v6 || *(_BYTE *)(v2 + 37) != 0 || *(_BYTE *)(v2 + 38) != 0 )
    return 0;
  dword_69CD0 = 0;
  sub_2D7E0(a1);
  v3 = malloc(a1: (char *)&loc_1517D + 3);
  sub_2BCF0(a1: v3);
  sub_1EDE0(a1: v3, a2: a1, a3: 65280, a4: 3);
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  while ( (inp(a1: 986) & 8) != 0 )
    ;
  sub_2F080(a1: v3 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
  sub_2A1C0(a1: aRestWav);
  j___delay(a1: 40);
  free(a1: v3);
  v5 = v6 / 5 + v4;
  if ( v5 > v6 )
    LOWORD(v5) = v6;
  *(_WORD *)(v2 + 64) = v5;
  dword_69CD0 = 1;
  return 1;
}
