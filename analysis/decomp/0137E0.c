// sub_137E0  @0x137E0-0x138E1
// Hex-Rays decompilation, verbatim.
int __cdecl sub_137E0(int a1, int a2)
{
  unsigned __int8 *v3; // [esp+0h] [ebp-1Ch]
  unsigned __int8 *v4; // [esp+4h] [ebp-18h]
  int v5; // [esp+Ch] [ebp-10h]
  int v6; // [esp+14h] [ebp-8h]
  int v7; // [esp+14h] [ebp-8h]

  v3 = (unsigned __int8 *)sub_2CFA0(a1);
  v4 = (unsigned __int8 *)sub_2CFA0(a1: a2);
  if ( v4[38] != 0 )
    return -1;
  v5 = abs(a1: *v3 - (unsigned int)*v4);
  if ( (unsigned int)abs(a1: v3[1] - (unsigned int)v4[1]) + v5 != 1 )
    return -1;
  v6 = sub_25110(a1: a2, a2: 0);
  if ( v6 == -1 )
    return -1;
  v7 = sub_251D0(a1: a2, a2: v6);
  if ( *(_BYTE *)(sub_18B30(a1: v7) + 11) == 1 )
    return 1;
  else
    return -1;
}
