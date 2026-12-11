// sub_23DF0  @0x23DF0-0x241AF
// Hex-Rays decompilation, verbatim.
int sub_23DF0()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  int i; // [esp+0h] [ebp-10h]
  int v5; // [esp+8h] [ebp-8h]
  int v6; // [esp+Ch] [ebp-4h]
  int v7; // [esp+Ch] [ebp-4h]

  v5 = malloc(a1: 22987);
  if ( v5 == 0 )
  {
    printf(a1: "Out of Memory on get save buffer!!!\n");
    exit(status: 1);
  }
  v6 = fopen(a1: aFdeSav, a2: &aRb_2[1]);
  fread(a1: v5, a2: 1, a3: 22987, a4: v6);
  fclose(a1: v6);
  sub_56627(a1: v5, a2: 22987);
  if ( sub_56608(a1: v5, a2: 22987) != *(_DWORD *)(v5 + 22983) )
  {
    sub_20580(a1: 0);
    v0 = sub_1FF30(a1: dword_643D0, a2: 520, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    sub_207F0(a1: v0);
  }
  memmove(a1: dword_64108, a2: v5 + 2211, a3: 2560);
  if ( dword_643CC != 0 )
    free(a1: dword_643CC);
  dword_643CC = sub_2A110(a1: aMiscVfs, a2: aFdePal);
  dword_69CF4 = *(unsigned __int8 *)(v5 + 12485);
  sub_227B0();
  free(a1: dword_6013C);
  dword_6013C = malloc(a1: 2211);
  if ( dword_6013C == 0 )
  {
    printf(a1: " Out of Memory at get fieldadr!!!\n");
    exit(status: 1);
  }
  memmove(a1: dword_6013C, a2: v5, a3: 2211);
  dword_64118 = *(unsigned __int8 *)(dword_6013C + 1);
  dword_6410C = *(unsigned __int8 *)(dword_6013C + 2);
  if ( dword_60150 != 0 )
    free(a1: dword_69CD8);
  dword_60150 = *(unsigned __int8 *)(v5 + 12484);
  dword_69CD8 = malloc(a1: 7680);
  if ( dword_69CD8 == 0 )
  {
    printf(a1: " Out of Memory at get ManDataSeg!!!\n");
    exit(status: 1);
  }
  memmove(a1: dword_69CD8, a2: v5 + 4771, a3: 80 * dword_60150);
  memmove(a1: &byte_640D8, a2: v5 + 12451, a3: 32);
  if ( dword_69CF0 != 0 )
    free(a1: dword_60138);
  v7 = fopen(a1: &aIconCel[1], a2: &aRb_2[1]);
  dword_69CF0 = 0;
  for ( i = 0; i < dword_60150; ++i )
    *(_BYTE *)(dword_69CD8 + 80 * i + 2) = sub_23020(a1: *(unsigned __int8 *)(dword_69CD8 + 80 * i + 7), a2: v7);
  fclose(a1: v7);
  dword_69CE8 = *(unsigned __int8 *)(v5 + 12483);
  dword_69CE4 = 24 * *(unsigned __int8 *)(v5 + 12486);
  dword_69CE0 = 24 * *(unsigned __int8 *)(v5 + 12487);
  dword_69CD4 = 24 * *(unsigned __int8 *)(v5 + 12488);
  dword_69CCC = 24 * *(unsigned __int8 *)(v5 + 12489);
  dword_64114 = *(unsigned __int8 *)(v5 + 12492);
  dword_643B8 = *(_DWORD *)(v5 + 12493);
  byte_60010 = *(_BYTE *)(v5 + 12497);
  byte_60158 = *(_BYTE *)(v5 + 12498);
  byte_60008 = *(_BYTE *)(v5 + 12499);
  byte_69D70 = *(_BYTE *)(v5 + 12500);
  v1 = free(a1: v5);
  v2 = sub_2E6A0(a1: v1);
  sub_2BC40(a1: v2);
  sub_1EAD0(a1: (int)&aFplyphaseSaf[3]);
  return sub_30A30(a1: dword_69CF4, a2: 0);
}
