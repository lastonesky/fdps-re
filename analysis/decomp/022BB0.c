// sub_22BB0  @0x22BB0-0x22DF7
// Hex-Rays decompilation, verbatim.
int __cdecl sub_22BB0(int a1)
{
  char v1; // al
  char v3[32]; // [esp+Ch] [ebp-34h] BYREF
  _BYTE *v4; // [esp+2Ch] [ebp-14h]
  int v5; // [esp+30h] [ebp-10h]
  int v6; // [esp+34h] [ebp-Ch]
  int i; // [esp+38h] [ebp-8h]
  int v8; // [esp+3Ch] [ebp-4h]

  sub_227B0();
  if ( dword_69CF0 != 0 )
    free(a1: dword_60138);
  dword_69CF0 = 0;
  v8 = fopen(a1: &aIconCel[1], a2: &aRb_2[1]);
  sprintf(a1: v3, a2: "map%02d.cod", a1);
  if ( dword_60140 != 0 )
    free(a1: dword_60140);
  dword_60140 = sub_2A110(a1: aFieldVfs, a2: v3);
  if ( dword_60150 != 0 )
    free(a1: dword_69CD8);
  dword_60150 = dword_64118;
  if ( dword_64118 != 0 )
  {
    dword_69CD8 = malloc(a1: 80 * dword_64118);
    for ( i = 0; i < dword_64118; ++i )
    {
      v6 = sub_2CFA0(a1: i);
      v5 = 80 * i + dword_64108;
      v4 = (_BYTE *)(dword_60140 + 6 * (i + dword_6410C) + 11);
      if ( i < dword_64114 )
      {
        memmove(a1: v6, a2: v5, a3: 80);
        *(_BYTE *)v6 = *v4;
        *(_BYTE *)(v6 + 1) = v4[2];
        v1 = sub_23020(a1: *(unsigned __int8 *)(v6 + 7), a2: v8);
        *(_BYTE *)(v6 + 2) = v1;
        *(_BYTE *)(v6 + 3) = 0;
        *(_BYTE *)(v6 + 4) = 0;
        *(_BYTE *)(v6 + 5) = 0;
        *(_BYTE *)(v6 + 6) = 2;
        *(_BYTE *)(v6 + 49) = -1;
        *(_WORD *)(v6 + 64) = *(_WORD *)(v6 + 66);
        *(_WORD *)(v6 + 68) = *(_WORD *)(v6 + 70);
        memset(a1: v6 + 34, a2: 0, a3: 6);
        sub_24D40(a1: i);
      }
      else
      {
        memset(a1: v6, a2: 0, a3: 80);
        *(_BYTE *)(v6 + 5) = 1;
      }
    }
  }
  free(a1: dword_60140);
  dword_60140 = 0;
  fclose(a1: v8);
  return sub_23800(a1, a2: 0, a3: 1);
}
