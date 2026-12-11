// sub_24A10  @0x24A10-0x24D11
// Hex-Rays decompilation, verbatim.
int __cdecl sub_24A10(int a1, int a2, unsigned __int8 *a3)
{
  int result; // eax
  char v4[32]; // [esp+0h] [ebp-44h] BYREF
  int v5; // [esp+20h] [ebp-24h]
  int v6; // [esp+24h] [ebp-20h]
  int v7; // [esp+28h] [ebp-1Ch]
  int v8; // [esp+2Ch] [ebp-18h]
  int v9; // [esp+30h] [ebp-14h]
  int v10; // [esp+34h] [ebp-10h]
  int v11; // [esp+38h] [ebp-Ch]
  int v12; // [esp+3Ch] [ebp-8h]
  int v13; // [esp+40h] [ebp-4h]
  unsigned __int8 *v14; // [esp+60h] [ebp+1Ch]

  if ( a3[2560] == 255 )
    return sub_1FF30(a1: dword_643D0, a2: 521, a3: a1 + 6820, a4: a2, a5: 208, a6: 0, a7: 109);
  if ( dword_69CF0 != 0 )
    free(a1: dword_60138);
  dword_69CF0 = 0;
  v13 = fopen(a1: &aIconCel[1], a2: &aRb_2[1]);
  sub_23020(a1: a3[7], a2: v13);
  fclose(a1: v13);
  v12 = dword_60138 + *(_DWORD *)(dword_60138 + 4);
  sub_15B80(a1: a1 + 6 + 26 * a2, a2, a3: 42);
  sub_15B80(a1: a1 + 31 + 26 * a2, a2, a3: 43);
  sub_15B80(a1: a1 + 39 + 19 * a2, a2, a3: 55);
  sub_15B80(a1: a1 + 60 + 19 * a2, a2, a3: 56);
  sub_15B80(a1: a1 + 93 + 20 * a2, a2, a3: 57);
  sub_5664B(a1: v12, a2: a1 + 8 + 10 * a2, a3: 24, a4: 24, a5: a2, a6: 0, a7: 0);
  v9 = a3[33];
  v14 = a3 + 2560;
  v5 = *((_DWORD *)v14 - 1);
  v6 = *((_DWORD *)v14 - 2);
  v7 = *((_DWORD *)v14 - 3);
  v8 = *((_DWORD *)v14 - 4);
  v10 = *v14 + 1;
  sprintf(a1: v4, a2: "fdetxt%02d.txt", v10);
  v11 = sub_2A110(a1: aFieldVfs, a2: v4);
  sub_1FF30(a1: v11, a2: 1, a3: a1 + 6837, a4: a2, a5: 208, a6: 0, a7: 109);
  free(a1: v11);
  sub_17520(a1: 19 * a2 + a1 + 67, a2, a3: v9, a4: 2, a5: 0);
  dword_6000C = 3;
  sub_17520(a1: a1 + 67 + 29 * a2, a2, a3: v10, a4: 2, a5: 0);
  dword_6000C = 1;
  sub_17520(a1: a1 + 100 + 19 * a2, a2, a3: v5, a4: 2, a5: 0);
  sub_17520(a1: a1 + 81 + 19 * a2, a2, a3: v6, a4: 2, a5: 0);
  dword_6000C = 2;
  sub_17520(a1: a1 + 100 + 29 * a2, a2, a3: v8, a4: 2, a5: 0);
  result = sub_17520(a1: a1 + 81 + 29 * a2, a2, a3: v7, a4: 2, a5: 0);
  dword_6000C = 0;
  return result;
}
