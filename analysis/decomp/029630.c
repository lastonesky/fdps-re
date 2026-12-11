// sub_29630  @0x29630-0x2A109
// Hex-Rays decompilation, verbatim.
int __fastcall sub_29630(int a1)
{
  int v1; // eax
  _DWORD *v2; // eax
  _DWORD *v4; // [esp+198h] [ebp-14h]
  int v5; // [esp+198h] [ebp-14h]
  int v6; // [esp+19Ch] [ebp-10h]
  int v7; // [esp+19Ch] [ebp-10h]
  int i; // [esp+1A4h] [ebp-8h]
  int j; // [esp+1A4h] [ebp-8h]
  int v10; // [esp+1A8h] [ebp-4h]
  int v11; // [esp+1A8h] [ebp-4h]
  int v12; // [esp+1A8h] [ebp-4h]
  int v13; // [esp+1A8h] [ebp-4h]
  int v14; // [esp+1A8h] [ebp-4h]

  byte_6403C = 16;
  byte_6403D = 16;
  dword_6403E = 1;
  dword_64042 = 1;
  dword_64046 = 32;
  byte_6404A = 0;
  dword_6404B = 16;
  dword_6404F = 18;
  sub_56560(a1);
  dword_64108 = malloc(a1: 2560);
  v4 = sub_39820(a1: (int)aMiscVfs);
  if ( v4 == nullptr )
  {
    printf(a1: "file not found: 'Misc.vfs'\n");
    exit(status: 1);
  }
  sub_18920(a1: v4);
  dword_643CC = sub_39940(a1: aFdePal_0, a2: (int)v4);
  if ( dword_643CC == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643E4 = sub_39940(a1: aFightPal, a2: (int)v4);
  if ( dword_643E4 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643C8 = sub_39940(a1: &aTicusorCel[2], a2: (int)v4);
  if ( dword_643C8 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643C4 = sub_39940(a1: aCommandCel, a2: (int)v4);
  if ( dword_643C4 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643E0 = sub_39940(a1: aShadowCel, a2: (int)v4);
  if ( dword_643E0 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643D8 = sub_39940(a1: &aIconstsCel[1], a2: (int)v4);
  if ( dword_643D8 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643B4 = sub_39940(a1: aMessageCel, a2: (int)v4);
  if ( dword_643B4 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643DC = sub_39940(a1: aNumberCel, a2: (int)v4);
  if ( dword_643DC == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643A8 = sub_39940(a1: &aUselbarCel[1], a2: (int)v4);
  if ( dword_643A8 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643A0 = sub_39940(a1: &aAlevupCel[1], a2: (int)v4);
  if ( dword_643A0 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643AC = sub_39940(a1: &aAnbasewavVfs[2], a2: (int)v4);
  if ( dword_643AC == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643BC = sub_39940(a1: aBaseaniVfs, a2: (int)v4);
  if ( dword_643BC == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643C0 = sub_39940(a1: aAdwinCel, a2: (int)v4);
  if ( dword_643C0 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  v6 = sub_39940(a1: &aIleasybarCel[2], a2: (int)v4);
  if ( v6 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643A4 = malloc(a1: 774);
  memset(a1: dword_643A4, a2: 0, a3: 774);
  for ( i = 0; i < 3; ++i )
    sub_5664B(a1: *(_DWORD *)(4 * i + v6 + 15) + v6, a2: dword_643A4 + 258 * i, a3: 43, a4: 6, a5: 43, a6: 0, a7: 0);
  free(a1: v6);
  v1 = sub_39940(a1: aBarCel, a2: (int)v4);
  v7 = v1;
  if ( v1 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643B0 = malloc(a1: 2808);
  memset(a1: dword_643B0, a2: 0, a3: 2808);
  for ( j = 0; j < 3; ++j )
    sub_5664B(a1: *(_DWORD *)(4 * j + v7 + 15) + v7, a2: dword_643B0 + 936 * j, a3: 117, a4: 8, a5: 117, a6: 0, a7: 0);
  free(a1: v7);
  free(a1: v4);
  v2 = sub_39820(a1: (int)aFieldVfs_0);
  v5 = (int)v2;
  if ( v2 == nullptr )
  {
    printf(a1: "file not found: 'field.vfs'\n");
    exit(status: 1);
  }
  dword_643D4 = sub_39940(a1: &aAndfdetxtFon[3], a2: (int)v2);
  if ( dword_643D4 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  dword_643D0 = sub_39940(a1: &aFdetxt00Txt[1], a2: v5);
  if ( dword_643D0 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  free(a1: v5);
  if ( access(a1: &aCelfmer1Tmp[3], a2: 0) != 0 )
  {
    sub_2ACF0(a1: dword_643E4);
    v10 = fopen(a1: &aCelfmer1Tmp[3], a2: &aElwb[2]);
    fwrite(a1: &dword_653F0, a2: 1, a3: 18432, a4: v10);
    fclose(a1: v10);
    v11 = fopen(a1: &aMfmer2Tmp[1], a2: &aElwb[2]);
    fwrite(a1: &byte_643F0, a2: 1, a3: 4096, a4: v11);
    fclose(a1: v11);
    sub_2ACF0(a1: dword_643CC);
    v12 = fopen(a1: &aElmer1Tmp[2], a2: &aElwb[2]);
    fwrite(a1: &dword_653F0, a2: 1, a3: 18432, a4: v12);
    fclose(a1: v12);
    v13 = fopen(a1: &aLevmer2Tmp[3], a2: &aElwb[2]);
    fwrite(a1: &byte_643F0, a2: 1, a3: 4096, a4: v13);
  }
  else
  {
    v14 = fopen(a1: &aElmer1Tmp[2], a2: &aBasrb[3]);
    fread(a1: &dword_653F0, a2: 1, a3: 18432, a4: v14);
    fclose(a1: v14);
    v13 = fopen(a1: &aLevmer2Tmp[3], a2: &aBasrb[3]);
    fread(a1: &byte_643F0, a2: 1, a3: 4096, a4: v13);
  }
  return fclose(a1: v13);
}
