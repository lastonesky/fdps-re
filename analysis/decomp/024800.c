// sub_24800  @0x24800-0x24A0E
// Hex-Rays decompilation, verbatim.
int __cdecl sub_24800(const char *a1)
{
  int v2; // [esp+0h] [ebp-1Ch]
  int v3; // [esp+4h] [ebp-18h]
  int v4; // [esp+8h] [ebp-14h]
  int v5; // [esp+10h] [ebp-Ch]
  int v6; // [esp+10h] [ebp-Ch]
  int i; // [esp+14h] [ebp-8h]
  int j; // [esp+14h] [ebp-8h]

  v2 = sub_2A110(a1: aMiscVfs, a2: a1);
  v3 = malloc(a1: 64000);
  sub_2D930(a1: v2, a2: 0, a3: v3, a4: 320, a5: 0, a6: 0, a7: 0, a8: 0);
  free(a1: v2);
  v4 = malloc(a1: 22987);
  v5 = fopen(a1: aFdeSav, a2: &aRb_2[1]);
  if ( v5 != 0 )
  {
    fread(a1: v4, a2: 1, a3: 22987, a4: v5);
    sub_56627(a1: v4, a2: 22987);
    fclose(a1: v5);
  }
  else
  {
    memset(a1: v4, a2: 255, a3: 22987);
  }
  for ( i = 0; i < 3; ++i )
  {
    dword_640F8[i] = *(unsigned __int8 *)(2600 * i + v4 + 12587 + 2560) != 255;
    sub_24A10(a1: v3 + 13 + 320 * (52 * i + 26), a2: 320, a3: 2600 * i + v4 + 12587);
  }
  free(a1: v4);
  if ( dword_69CF0 != 0 )
    free(a1: dword_60138);
  dword_69CF0 = 0;
  v6 = fopen(a1: &aIconCel[1], a2: &aRb_2[1]);
  for ( j = 0; j < dword_64114; ++j )
    sub_23020(a1: *(unsigned __int8 *)(dword_64108 + 80 * j + 7), a2: v6);
  fclose(a1: v6);
  return v3;
}
