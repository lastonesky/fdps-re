// sub_11E50  @0x11E50-0x120C4
// Hex-Rays decompilation, verbatim.
int __cdecl sub_11E50(int a1, int a2, int a3, int a4, signed int a5, int a6)
{
  int v6; // eax
  int v7; // ebx
  int n; // [esp+8h] [ebp-2Ch]
  unsigned __int8 *v10; // [esp+10h] [ebp-24h]
  _BYTE *v11; // [esp+14h] [ebp-20h]
  int m; // [esp+1Ch] [ebp-18h]
  int i; // [esp+1Ch] [ebp-18h]
  int k; // [esp+20h] [ebp-14h]
  int j; // [esp+20h] [ebp-14h]
  int v16; // [esp+24h] [ebp-10h]
  int v17; // [esp+28h] [ebp-Ch]
  int v18; // [esp+2Ch] [ebp-8h]
  int v19; // [esp+54h] [ebp+20h]

  v16 = 0;
  v17 = *(__int16 *)dword_60144;
  v18 = *(__int16 *)(dword_60144 + 2);
  if ( a4 >= 16 )
  {
    v19 = a4 - 16;
    for ( i = 0; i < v17; ++i )
    {
      if ( (int)abs(a1: i - a1) <= v19 )
        *(_BYTE *)(dword_60144 + 2 * (i + v17 * a2) + 5) = 0;
    }
    for ( j = 0; j < v18; ++j )
    {
      if ( (int)abs(a1: j - a2) <= v19 )
        *(_BYTE *)(dword_60144 + 2 * (a1 + v17 * j) + 5) = 0;
    }
  }
  else
  {
    v6 = sub_18B60(a1: 0);
    sub_10DE0(a1: v6, a2: a1, a3: a2, a4);
    if ( a5 != 0 )
    {
      v11 = (_BYTE *)(dword_60144 + 5);
      for ( k = 0; k < v18; ++k )
      {
        for ( m = 0; m < v17; ++m )
        {
          v7 = abs(a1: m - a1);
          if ( (int)(abs(a1: k - a2) + v7) < a5 )
            *v11 = -1;
          v11 += 2;
        }
      }
    }
  }
  for ( n = 0; n < dword_60150; ++n )
  {
    v10 = (unsigned __int8 *)sub_2CFA0(a1: n);
    if ( (v10[5] & 1) == 0
      && *(unsigned __int8 *)(2 * (*v10 + v17 * v10[1]) + dword_60144 + 5) != 255
      && (a6 == 0 && v10[6] == 0 || a6 == 1 && v10[6] != 0 || a6 == 2 && v10[6] == 1 || a6 == 3 && v10[6] == 2) )
    {
      if ( a3 != 0 )
        *(_BYTE *)(v16 + a3) = n;
      ++v16;
    }
  }
  return v16;
}
