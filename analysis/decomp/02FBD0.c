// sub_2FBD0  @0x2FBD0-0x2FD96
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2FBD0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  int result; // eax
  int k; // [esp+0h] [ebp-3Ch]
  int j; // [esp+4h] [ebp-38h]
  int i; // [esp+8h] [ebp-34h]
  int v12; // [esp+Ch] [ebp-30h]
  int v13; // [esp+10h] [ebp-2Ch]
  int v14; // [esp+14h] [ebp-28h]
  int v15; // [esp+18h] [ebp-24h]
  int v16; // [esp+1Ch] [ebp-20h]
  int v17; // [esp+20h] [ebp-1Ch]
  int v18; // [esp+24h] [ebp-18h]
  int v19; // [esp+28h] [ebp-14h]
  int v21; // [esp+38h] [ebp-4h]

  v12 = a5 / a7;
  if ( a5 % a7 != 0 )
    ++v12;
  v13 = a6 / a8;
  if ( a6 % a8 != 0 )
    ++v13;
  v17 = a8 / 2;
  v15 = a8;
  v19 = 0;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= v13 )
      break;
    v14 = a7;
    v16 = a7 / 2;
    v18 = 0;
    if ( a8 + v19 > a6 )
      v15 = a6 - v19;
    for ( j = 0; j < v12; ++j )
    {
      if ( a7 + v18 > a5 )
        v14 = a5 - v18;
      v21 = a3;
      for ( k = 0; k < v15; ++k )
      {
        memset(a1: v18 + v21, a2: *(unsigned __int8 *)(v16 + a2 * v17 + a1), a3: v14);
        v21 += a4;
      }
      v18 += v14;
      v16 += a7;
      if ( v16 >= a5 )
      {
        v14 = a5 % a7;
        v16 = a5 - a5 % a7;
      }
    }
    v19 += v15;
    a3 += a8 * a4;
    v17 += a8;
    if ( v17 >= a6 )
    {
      v15 = a6 % a8;
      v17 = a6 - a6 % a8;
    }
  }
  return result;
}
