// sub_18D50  @0x18D50-0x19224
// Hex-Rays decompilation, verbatim.
int __cdecl sub_18D50(int a1, int a2)
{
  char v3[16]; // [esp+0h] [ebp-60h] BYREF
  _BYTE v4[8]; // [esp+10h] [ebp-50h] BYREF
  int v5; // [esp+18h] [ebp-48h]
  _BYTE v6[8]; // [esp+1Ch] [ebp-44h] BYREF
  int v7; // [esp+24h] [ebp-3Ch]
  int v8; // [esp+28h] [ebp-38h]
  int v9; // [esp+2Ch] [ebp-34h]
  int v10; // [esp+30h] [ebp-30h]
  int v11; // [esp+34h] [ebp-2Ch]
  int v12; // [esp+38h] [ebp-28h]
  int v13; // [esp+3Ch] [ebp-24h]
  int v14; // [esp+40h] [ebp-20h]
  int v15; // [esp+44h] [ebp-1Ch]
  int v16; // [esp+48h] [ebp-18h]
  int i; // [esp+4Ch] [ebp-14h]
  unsigned __int8 *v18; // [esp+50h] [ebp-10h]
  unsigned __int8 *v19; // [esp+54h] [ebp-Ch]
  int v20; // [esp+58h] [ebp-8h]
  int v21; // [esp+5Ch] [ebp-4h]

  v9 = 0;
  v10 = 0;
  v21 = fopen(a1: &aNfmer1Tmp[1], a2: aRb);
  fread(a1: &dword_653F0, a2: 1, a3: 18432, a4: v21);
  fclose(a1: v21);
  v21 = fopen(a1: &aNnfmer2Tmp[2], a2: aRb);
  fread(a1: &byte_643F0, a2: 1, a3: 4096, a4: v21);
  fclose(a1: v21);
  dword_64004 = sub_2A110(a1: aMiscVfs, a2: &aNnfigbarCel[2]);
  dword_64000 = malloc(a1: 2500);
  for ( i = 0; i < 4; ++i )
    sub_2D930(a1: dword_64004, a2: i + 4, a3: dword_64000, a4: 125, a5: 0, a6: 5 * i, a7: 0, a8: 0);
  v18 = (unsigned __int8 *)sub_2CFA0(a1);
  v19 = (unsigned __int8 *)sub_2CFA0(a1: a2);
  v15 = v18[7];
  v14 = v19[7];
  sprintf(a1: v3, a2: "Stand%03d.saf", v14);
  v12 = sub_2A110(a1: aFightVfs, a2: v3);
  v7 = v12;
  sub_14540(a1: v6, a2: 1);
  sprintf(a1: v3, a2: "Stand%03d.saf", v15);
  v11 = sub_2A110(a1: aFightVfs, a2: v3);
  v5 = v11;
  sub_14540(a1: v4, a2: 1);
  sprintf(a1: v3, a2: "Act%03d.saf", v15);
  v13 = sub_2A110(a1: aFigactVfs, a2: v3);
  v20 = sub_140E0(a1: v13, a2: 0);
  v16 = *(unsigned __int8 *)(v20 + 4);
  if ( sub_137E0(a1, a2) == 1 )
  {
    sprintf(a1: v3, a2: "Act%03d.saf", v14);
    v9 = sub_2A110(a1: aFigactVfs, a2: v3);
  }
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  sub_2B790(a1: *v19, a2: v19[1]);
  if ( byte_69D0B != 0 )
    --byte_69D0B;
  sprintf(a1: v3, a2: "Back%02d.saf", (unsigned __int8)byte_69D0B);
  v8 = sub_2A110(a1: aBackgrndVfs, a2: v3);
  if ( v16 != 0 )
  {
    v10 = v8;
    sub_2B790(a1: *v18, a2: v18[1]);
    if ( byte_69D0B != 0 )
      --byte_69D0B;
    sprintf(a1: v3, a2: "Back%02d.saf", (unsigned __int8)byte_69D0B);
    v8 = sub_2A110(a1: aBackgrndVfs, a2: v3);
  }
  sub_22F10(a1: dword_643E4, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  sub_194C0(a1, a2, a3: v16, a4: v4, a5: v6, a6: v8);
  if ( sub_196B0(a1, a2, a3: v13, a4: v4, a5: v6, a6: v8, a7: v10) != 0 && sub_137E0(a1, a2) == 1 )
    sub_196B0(a1: a2, a2: a1, a3: v9, a4: v6, a5: v4, a6: v8, a7: v8);
  free(a1: v8);
  free(a1: v12);
  free(a1: v11);
  free(a1: v13);
  if ( v9 != 0 )
    free(a1: v9);
  if ( v10 != 0 )
    free(a1: v10);
  free(a1: dword_64004);
  free(a1: dword_64000);
  memset(a1: 655360, a2: 0, a3: 64000);
  sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  v21 = fopen(a1: &aNnnmer1Tmp[3], a2: aRb);
  fread(a1: &dword_653F0, a2: 1, a3: 18432, a4: v21);
  fclose(a1: v21);
  v21 = fopen(a1: &aNnnmer2Tmp[3], a2: aRb);
  fread(a1: &byte_643F0, a2: 1, a3: 4096, a4: v21);
  return fclose(a1: v21);
}
