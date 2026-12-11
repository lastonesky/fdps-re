// sub_2BFB0  @0x2BFB0-0x2C0B7
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2BFB0(int a1)
{
  int result; // eax
  int i; // [esp+0h] [ebp-Ch]
  int j; // [esp+0h] [ebp-Ch]
  int k; // [esp+4h] [ebp-8h]
  int v5; // [esp+8h] [ebp-4h]

  for ( i = 0; i < dword_69CDC; ++i )
    *(_DWORD *)(4 * i + a1) = i;
  for ( j = 0; ; ++j )
  {
    result = dword_69CDC - 1;
    if ( dword_69CDC - 1 <= j )
      break;
    for ( k = 0; dword_69CDC - j - 1 > k; ++k )
    {
      if ( (unsigned __int8)byte_69CFE[*(_DWORD *)(a1 + 4 * k)] > (unsigned __int8)byte_69CFE[*(_DWORD *)(a1 + 4 * k + 4)] )
      {
        v5 = *(_DWORD *)(a1 + 4 * k);
        *(_DWORD *)(4 * k + a1) = *(_DWORD *)(4 * k + a1 + 4);
        *(_DWORD *)(4 * k + a1 + 4) = v5;
      }
    }
  }
  return result;
}
