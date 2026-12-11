// sub_29050  @0x29050-0x290CF
// Hex-Rays decompilation, verbatim.
bool __cdecl sub_29050(int a1)
{
  int v2; // [esp+0h] [ebp-10h]

  v2 = sub_2CFA0(a1);
  return *(_BYTE *)(v2 + 32) == 25
      || *(unsigned __int8 *)(v2 + 32) >= 0x21u && *(unsigned __int8 *)(v2 + 32) <= 0x22u
      || *(unsigned __int8 *)(v2 + 32) >= 0x24u && *(unsigned __int8 *)(v2 + 32) <= 0x26u
      || *(unsigned __int8 *)(v2 + 7) >= 0x3Cu && *(unsigned __int8 *)(v2 + 7) <= 0x44u;
}
