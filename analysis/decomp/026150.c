// sub_26150  @0x26150-0x261F5
// Hex-Rays decompilation, verbatim.
int __cdecl sub_26150(int a1)
{
  int i; // [esp+0h] [ebp-10h]
  int v3; // [esp+4h] [ebp-Ch]
  int v4; // [esp+8h] [ebp-8h]

  v3 = 0;
  for ( i = 0; i < dword_60150; ++i )
  {
    v4 = sub_2CFA0(a1: i);
    if ( (*(_BYTE *)(v4 + 5) & 1) == 0 && *(unsigned __int8 *)(v4 + 49) != 255 && *(__int16 *)(v4 + 64) <= 0 )
      memmove(a1: a1 + 3 * v3++, a2: v4 + 49, a3: 3);
  }
  return v3;
}
