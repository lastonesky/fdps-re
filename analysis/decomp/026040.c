// sub_26040  @0x26040-0x26144
// Hex-Rays decompilation, verbatim.
int __cdecl sub_26040(int a1, int a2)
{
  _BYTE *v2; // edx
  int result; // eax
  int v4; // [esp+10h] [ebp-24h]
  int v5; // [esp+18h] [ebp-1Ch]
  int i; // [esp+24h] [ebp-10h]
  int v7; // [esp+30h] [ebp-4h]

  v5 = sub_2CFA0(a1);
  v4 = sub_2CFA0(a1);
  v7 = *(unsigned __int8 *)sub_18B30(a1: *(unsigned __int8 *)(v4 + 2 * a2 + 11));
  for ( i = 0; i < 8; ++i )
  {
    if ( (*(_BYTE *)(v5 + 2 * i + 10) & 0x40) != 0 )
    {
      v2 = (_BYTE *)sub_18B30(a1: *(unsigned __int8 *)(v5 + 2 * i + 11));
      if ( *v2 != 0 && (v7 <= 21 && (unsigned __int8)*v2 <= 0x15u || v7 > 21 && (unsigned __int8)*v2 > 0x15u) )
        *(_BYTE *)(v5 + 2 * i + 10) = 0;
    }
  }
  result = v5 + 2 * a2;
  *(_BYTE *)(result + 10) = 64;
  return result;
}
