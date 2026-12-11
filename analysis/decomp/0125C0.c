// sub_125C0  @0x125C0-0x126AB
// Hex-Rays decompilation, verbatim.
int __cdecl sub_125C0(int a1, int a2, int a3)
{
  int v4; // [esp+0h] [ebp-18h]
  int v5; // [esp+8h] [ebp-10h]
  int v6; // [esp+8h] [ebp-10h]
  unsigned __int8 *v7; // [esp+Ch] [ebp-Ch]

  v7 = (unsigned __int8 *)sub_2CFA0(a1);
  if ( v7[38] != 0 )
    return -1;
  v4 = abs(a1: a2 - (unsigned int)*v7);
  if ( (unsigned int)abs(a1: a3 - (unsigned int)v7[1]) + v4 != 1 )
    return -1;
  v5 = sub_25110(a1, a2: 0);
  if ( v5 == -1 )
    return -1;
  v6 = sub_251D0(a1, a2: v5);
  if ( *(unsigned __int8 *)(sub_18B30(a1: v6) + 11) <= 1u )
    return 1;
  else
    return -1;
}
