// sub_2F910  @0x2F910-0x2FBC1
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2F910(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11)
{
  int v11; // eax
  int v12; // ebx
  int v13; // eax
  int j; // [esp+0h] [ebp-3Ch]
  int ii; // [esp+0h] [ebp-3Ch]
  int i; // [esp+4h] [ebp-38h]
  int n; // [esp+4h] [ebp-38h]
  int v19; // [esp+8h] [ebp-34h]
  int k; // [esp+8h] [ebp-34h]
  int m; // [esp+8h] [ebp-34h]
  int v22; // [esp+Ch] [ebp-30h]
  int v23; // [esp+10h] [ebp-2Ch]
  int v24; // [esp+14h] [ebp-28h]
  int v25; // [esp+18h] [ebp-24h]
  int v26; // [esp+1Ch] [ebp-20h]
  int v27; // [esp+20h] [ebp-1Ch]
  int v28; // [esp+24h] [ebp-18h]
  int v29; // [esp+28h] [ebp-14h]
  int v30; // [esp+2Ch] [ebp-10h]
  int v31; // [esp+38h] [ebp-4h]

  v22 = a8 * a7;
  v31 = malloc(a1: 4 * a8 * a7);
  v19 = 0;
  for ( i = 0; i < a8; ++i )
  {
    for ( j = 0; j < a7; ++j )
    {
      *(_WORD *)(v19 + v31) = j;
      *(_WORD *)(v19 + v31 + 2) = i;
      v19 += 4;
    }
  }
  for ( k = 0; k < v22; ++k )
  {
    v11 = rand(a1: k);
    v12 = v11 % a8 * a7;
    v13 = rand(a1: v11 / a8);
    v23 = *(_DWORD *)(v31 + 4 * k);
    *(_DWORD *)(4 * k + v31) = *(_DWORD *)(4 * (v12 + v13 % a7) + v31);
    *(_DWORD *)(4 * (v12 + v13 % a7) + v31) = v23;
  }
  v28 = a5 / a9 / a7;
  v30 = a6 / a10 / a8;
  if ( a5 / a9 % a7 != 0 )
    ++v28;
  if ( a6 / a10 % a8 != 0 )
    ++v30;
  for ( m = 0; m < v22; ++m )
  {
    v26 = *(__int16 *)(v31 + 4 * m);
    v27 = *(__int16 *)(v31 + 4 * m + 2);
    for ( n = 0; n < v30; ++n )
    {
      v25 = (v27 + a7 * n) * a10;
      for ( ii = 0; ii < v28; ++ii )
      {
        v29 = a7 * ii + v26;
        if ( v29 < a5 && v25 < a6 )
        {
          if ( a2 != 0 )
            v24 = a9 * v29;
          else
            v24 = 0;
          sub_2F080(a1: v24 + a1 + a2 * v25, a2, a3: a9 * v29 + a3 + a4 * v25, a4, a5: a9, a6: a10);
        }
      }
    }
    j___delay(a1: a11);
  }
  return free(a1: v31);
}
