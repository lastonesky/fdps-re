// sub_332E0  @0x332E0-0x33439
// Hex-Rays decompilation, verbatim.
int __cdecl sub_332E0(int a1, int a2, int *a3)
{
  __int16 *v4; // [esp+0h] [ebp-28h]
  unsigned __int8 *v5; // [esp+8h] [ebp-20h]
  unsigned __int8 *v6; // [esp+8h] [ebp-20h]
  int i; // [esp+Ch] [ebp-1Ch]
  int v8; // [esp+10h] [ebp-18h]
  int v9; // [esp+14h] [ebp-14h]
  int v10; // [esp+18h] [ebp-10h]
  int v11; // [esp+1Ch] [ebp-Ch]
  int v12; // [esp+24h] [ebp-4h]

  v5 = (unsigned __int8 *)sub_18B30(a1: a2);
  v12 = *v5;
  v4 = (__int16 *)sub_23920(a1);
  v8 = *(__int16 *)(v5 + 1) + *(__int16 *)((char *)v4 + 55);
  v9 = *(__int16 *)(v5 + 5) + *(__int16 *)((char *)v4 + 57);
  v11 = *(__int16 *)(v5 + 3) + v4[31];
  v10 = *(__int16 *)(v5 + 7) + v4[31];
  for ( i = 0; i < 8; ++i )
  {
    v6 = (unsigned __int8 *)sub_18B30(a1: HIBYTE(v4[i + 5]));
    if ( (v4[i + 5] & 0x40) != 0 && (v12 <= 21 && *v6 > 0x15u || v12 > 21 && *v6 <= 0x15u) )
    {
      v8 += *(__int16 *)(v6 + 1);
      v9 += *(__int16 *)(v6 + 5);
      v11 += *(__int16 *)(v6 + 3);
      v10 += *(__int16 *)(v6 + 7);
    }
  }
  *a3 = v8;
  a3[1] = v9;
  a3[2] = v11;
  a3[3] = v10;
  return v10;
}
