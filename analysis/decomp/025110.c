// sub_25110  @0x25110-0x251CB
// Hex-Rays decompilation, verbatim.
int __cdecl sub_25110(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-18h]
  int i; // [esp+Ch] [ebp-Ch]
  int v5; // [esp+10h] [ebp-8h]

  v3 = sub_2CFA0(a1);
  for ( i = 0; ; ++i )
  {
    if ( i >= 8 )
      return -1;
    if ( (*(_BYTE *)(v3 + 2 * i + 10) & 0x40) == 0 )
      continue;
    v5 = *(unsigned __int8 *)sub_18B30(a1: *(unsigned __int8 *)(v3 + 2 * i + 11));
    if ( a2 != 0 )
      break;
    if ( v5 > 0 && v5 <= 21 )
      return i;
LABEL_4:
    ;
  }
  if ( v5 <= 21 || v5 > 39 )
    goto LABEL_4;
  return i;
}
