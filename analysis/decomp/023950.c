// sub_23950  @0x23950-0x23A8D
// Hex-Rays decompilation, verbatim.
int sub_23950()
{
  int result; // eax
  int v1; // [esp+Ch] [ebp-10h]
  int v2; // [esp+10h] [ebp-Ch]
  int i; // [esp+14h] [ebp-8h]
  int j; // [esp+18h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_60150 )
      break;
    v2 = sub_2CFA0(a1: i);
    for ( j = 0; j < dword_64114; ++j )
    {
      v1 = 80 * j + dword_64108;
      if ( *(_BYTE *)(v2 + 8) == *(_BYTE *)(v1 + 8) && (*(_BYTE *)(v2 + 8) != 0 || sub_109B0(a1: i) == 0) )
      {
        memmove(a1: v1, a2: v2, a3: 80);
        memset(a1: v1 + 34, a2: 0, a3: 6);
        *(_BYTE *)(v1 + 5) &= 1u;
        if ( *(_BYTE *)(v1 + 5) != 1 )
          *(_WORD *)(v1 + 64) = *(_WORD *)(v1 + 66);
        *(_WORD *)(v1 + 68) = *(_WORD *)(v1 + 70);
        if ( *(unsigned __int8 *)(v1 + 60) > 0x63u )
          *(_BYTE *)(v1 + 60) = 0;
        sub_23A90(a1: j);
      }
    }
  }
  return result;
}
