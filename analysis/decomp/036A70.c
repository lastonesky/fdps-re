// sub_36A70  @0x36A70-0x36C0A
// Hex-Rays decompilation, verbatim.
int sub_36A70()
{
  int result; // eax
  int v1; // [esp+0h] [ebp-80h]
  int m; // [esp+4h] [ebp-7Ch]
  int v3; // [esp+20h] [ebp-60h]
  int k; // [esp+24h] [ebp-5Ch]
  int v5; // [esp+40h] [ebp-40h]
  int j; // [esp+44h] [ebp-3Ch]
  int i; // [esp+78h] [ebp-8h]
  int v8; // [esp+7Ch] [ebp-4h]

  for ( i = 19; i <= 21; ++i )
  {
    v8 = sub_2CFA0(a1: i);
    *(_BYTE *)(v8 + 52) &= 0xF0u;
  }
  for ( j = 17; j <= 17; ++j )
  {
    v5 = sub_2CFA0(a1: j);
    *(_BYTE *)(v5 + 52) &= 0xF0u;
  }
  for ( k = 13; k <= 13; ++k )
  {
    v3 = sub_2CFA0(a1: k);
    *(_BYTE *)(v3 + 52) &= 0xF0u;
  }
  for ( m = 8; ; ++m )
  {
    result = m;
    if ( m > 9 )
      break;
    v1 = sub_2CFA0(a1: m);
    *(_BYTE *)(v1 + 52) &= 0xF0u;
  }
  return result;
}
