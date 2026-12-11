// sub_312B0  @0x312B0-0x31466
// Hex-Rays decompilation, verbatim.
int sub_312B0()
{
  char v1[20]; // [esp+0h] [ebp-1Ch] BYREF
  int i; // [esp+14h] [ebp-8h]
  int v3; // [esp+18h] [ebp-4h]

  if ( dword_60124 != 0 )
    free(a1: dword_60124);
  sprintf(a1: v1, a2: "fdetxt%02d.txt", dword_69CF4 + 1);
  dword_60124 = sub_2A110(a1: aFieldVfs, a2: v1);
  sprintf(a1: v1, a2: "Shop%02d.dat", dword_69CF4);
  dword_69D80 = sub_2A110(a1: aFieldVfs, a2: v1);
  if ( dword_60150 != 0 && dword_69CD8 != dword_64108 )
    free(a1: dword_69CD8);
  dword_60150 = dword_64114;
  dword_69CD8 = dword_64108;
  for ( i = 0; i < dword_69CDC; ++i )
  {
    free(a1: dword_69CB0[i]);
    free(a1: dword_69C20[i]);
    free(a1: dword_69C98[i]);
  }
  dword_69CDC = 0;
  if ( dword_69CF0 != 0 )
    free(a1: dword_60138);
  dword_69CF0 = 0;
  v3 = fopen(a1: aIconCel_0, a2: &unk_61F30);
  for ( i = 0; i < dword_64114; ++i )
    sub_23020(a1: *(unsigned __int8 *)(dword_64108 + 80 * i + 7), a2: v3);
  return fclose(a1: v3);
}
