// sub_2E4A0  @0x2E4A0-0x2E69C
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2E4A0(int a1, int a2, int a3, int a4, int a5)
{
  int result; // eax
  int v6; // [esp+0h] [ebp-3Ch]
  int v7; // [esp+4h] [ebp-38h]
  int i; // [esp+8h] [ebp-34h]
  int j; // [esp+Ch] [ebp-30h]
  int v10; // [esp+18h] [ebp-24h]
  int v11; // [esp+1Ch] [ebp-20h]
  int v12; // [esp+20h] [ebp-1Ch]
  int v13; // [esp+24h] [ebp-18h]
  int v14; // [esp+28h] [ebp-14h]
  int v15; // [esp+2Ch] [ebp-10h]
  int v16; // [esp+30h] [ebp-Ch]
  int v17; // [esp+34h] [ebp-8h]
  int v18; // [esp+38h] [ebp-4h]

  v17 = *(__int16 *)(dword_69CB0[0] + 7);
  v18 = *(__int16 *)(dword_69CB0[0] + 9);
  v10 = (a2 - 156 * a4) / 3072;
  v12 = (a2 - 156 * a4) % 3072;
  v11 = (a3 - 96 * a4) / 3072;
  v13 = (a3 - 96 * a4) % 3072;
  if ( v13 < 0 )
  {
    v13 += 3072;
    --v11;
  }
  if ( v12 < 0 )
  {
    v12 += 3072;
    --v10;
  }
  v15 = v10;
  v16 = v12;
  v6 = a1 + 1284;
  result = memset(a1, a2: 0, a3: 64000);
  for ( i = 0; i < 192; ++i )
  {
    v14 = 24 * ((v13 - (__CFSHL__(v13 >> 31, 7) + (v13 >> 31 << 7))) >> 7);
    if ( v11 >= 0 && v11 < v18 )
    {
      v7 = v14 + *(_DWORD *)(a5 + 4 * (v10 + (v11 << 6)));
      for ( j = 0; j < 312; ++j )
      {
        if ( v10 >= 0 && v10 < v17 )
          *(_BYTE *)(j + v6) = *(_BYTE *)(v7 + ((v12 - (__CFSHL__(v12 >> 31, 7) + (v12 >> 31 << 7))) >> 7));
        v12 += a4;
        if ( v12 >= 3072 )
        {
          ++v10;
          v12 -= 3072;
          v7 = v14 + *(_DWORD *)(a5 + 4 * (v10 + (v11 << 6)));
        }
      }
    }
    v10 = v15;
    v12 = v16;
    v13 += a4;
    if ( v13 >= 3072 )
    {
      ++v11;
      v13 -= 3072;
    }
    v6 += 320;
    result = i;
  }
  return result;
}
