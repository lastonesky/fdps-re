// sub_23A90  @0x23A90-0x23B89
// Hex-Rays decompilation, verbatim.
int __cdecl sub_23A90(int a1)
{
  __int16 *v2; // [esp+Ch] [ebp-24h]
  int v3; // [esp+14h] [ebp-1Ch]
  int i; // [esp+18h] [ebp-18h]
  __int16 v5; // [esp+1Ch] [ebp-14h]
  __int16 v6; // [esp+20h] [ebp-10h]
  int v7; // [esp+24h] [ebp-Ch]
  __int16 v8; // [esp+28h] [ebp-8h]

  v2 = (__int16 *)(80 * a1 + dword_64108);
  v5 = *(__int16 *)((char *)v2 + 55);
  v6 = *(__int16 *)((char *)v2 + 57);
  v7 = v2[31];
  v8 = v2[31];
  for ( i = 0; i < 8; ++i )
  {
    if ( (v2[i + 5] & 0x40) != 0 )
    {
      v3 = sub_18B30(a1: HIBYTE(v2[i + 5]));
      v5 += *(_WORD *)(v3 + 1);
      v6 += *(_WORD *)(v3 + 5);
      v8 += *(_WORD *)(v3 + 3);
      v7 += *(__int16 *)(v3 + 7);
    }
  }
  v2[36] = v5;
  v2[37] = v6;
  v2[38] = v8;
  v2[39] = v7;
  return v7;
}
