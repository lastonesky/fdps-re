// sub_227B0  @0x227B0-0x22BAD
// Hex-Rays decompilation, verbatim.
int sub_227B0()
{
  int v0; // eax
  int v1; // eax
  int v2; // eax
  char v4[32]; // [esp+0h] [ebp-38h] BYREF
  int v5; // [esp+20h] [ebp-18h]
  int v6; // [esp+24h] [ebp-14h]
  int v7; // [esp+28h] [ebp-10h]
  int v8; // [esp+2Ch] [ebp-Ch]
  int *v9; // [esp+30h] [ebp-8h]
  int i; // [esp+34h] [ebp-4h]

  for ( i = 0; i < dword_69CDC; ++i )
  {
    free(a1: dword_69CB0[i]);
    free(a1: dword_69C20[i]);
    free(a1: dword_69C98[i]);
  }
  if ( dword_60124 != 0 )
    free(a1: dword_60124);
  sprintf(a1: v4, a2: "fdetxt%02d.txt", dword_69CF4 + 1);
  dword_60124 = sub_2A110(a1: aFieldVfs, a2: v4);
  if ( dword_6013C != 0 )
    free(a1: dword_6013C);
  sprintf(a1: v4, a2: "map%02d.dat", dword_69CF4);
  dword_6013C = sub_2A110(a1: aFieldVfs, a2: v4);
  dword_64118 = *(unsigned __int8 *)(dword_6013C + 1);
  dword_6410C = *(unsigned __int8 *)(dword_6013C + 2);
  if ( dword_60148 != 0 )
    free(a1: dword_60148);
  sprintf(a1: v4, a2: "M%02d.dtl", dword_69CF4);
  dword_60148 = sub_2A110(a1: aField1Vfs, a2: v4);
  sprintf(a1: v4, a2: "dsc%02d.dat", dword_69CF4);
  v9 = (int *)sub_2A110(a1: aField2Vfs, a2: v4);
  dword_69CDC = *v9;
  for ( i = 0; i < dword_69CDC; ++i )
  {
    v8 = 8 * i + 1;
    dword_69BF0[i] = v9[v8];
    dword_69C08[i] = v9[v8 + 1];
    dword_69C80[i] = v9[v8 + 2];
    dword_69C68[i] = v9[v8 + 3];
    dword_69C50[i] = v9[v8 + 4];
    dword_69C38[i] = v9[v8 + 5];
    byte_69CFE[i] = v9[v8 + 6];
    byte_69CF8[i] = v9[v8 + 7];
    sprintf(a1: v4, a2: "m%02d%d.mpl", dword_69CF4, i);
    v0 = sub_2A110(a1: aField1Vfs, a2: v4);
    dword_69CB0[i] = v0;
    sprintf(a1: v4, a2: "m%02d%d.cel", dword_69CF4, i);
    v1 = sub_2A110(a1: aField1Vfs, a2: v4);
    dword_69C20[i] = v1;
    sprintf(a1: v4, a2: "attr%02d%d.dat", dword_69CF4, i);
    v2 = sub_2A110(a1: aField2Vfs, a2: v4);
    dword_69C98[i] = v2;
  }
  free(a1: v9);
  if ( dword_60144 != 0 )
    free(a1: dword_60144);
  v7 = *(__int16 *)(dword_69CB0[0] + 7);
  v5 = *(__int16 *)(dword_69CB0[0] + 9);
  v6 = 2 * v5 * v7 + 4;
  dword_60144 = malloc(a1: v6);
  *(_WORD *)dword_60144 = v7;
  *(_WORD *)(dword_60144 + 2) = v5;
  return sub_10B20();
}
