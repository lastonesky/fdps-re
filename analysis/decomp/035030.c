// sub_35030  @0x35030-0x3550C
// Hex-Rays decompilation, verbatim.
int __cdecl sub_35030(int a1, int a2, int a3)
{
  int v4; // [esp+0h] [ebp-40h]
  int v5; // [esp+8h] [ebp-38h]
  int i; // [esp+10h] [ebp-30h]
  unsigned int v7; // [esp+10h] [ebp-30h]
  int v8; // [esp+14h] [ebp-2Ch]
  int v9; // [esp+14h] [ebp-2Ch]
  unsigned int v10; // [esp+18h] [ebp-28h]
  int v11; // [esp+1Ch] [ebp-24h]
  int v12; // [esp+20h] [ebp-20h]
  int v13; // [esp+24h] [ebp-1Ch]
  int v14; // [esp+2Ch] [ebp-14h]
  int v15; // [esp+30h] [ebp-10h]
  int v16; // [esp+34h] [ebp-Ch]
  int v17; // [esp+38h] [ebp-8h]

  v11 = 0;
  v12 = 0;
  v15 = 0;
  while ( v15 == 0 )
  {
    v14 = sub_178E0();
    if ( v14 == 1 )
    {
      v15 = -1;
    }
    else if ( v14 == 28 || v14 == 57 )
    {
      v15 = 1;
    }
    else
    {
      if ( v14 == 77 && a1 - 1 > v12 )
      {
        if ( v11 + 3 <= ++v12 )
          v11 += 3;
      }
      else if ( v14 == 75 && v12 > 0 )
      {
        if ( --v12 < v11 )
          v11 -= 3;
      }
      else if ( v14 == 72 && v12 > 2 )
      {
        v12 -= 3;
        if ( v12 < v11 )
          v11 -= 3;
      }
      else
      {
        if ( v14 != 80 || a1 - 3 <= v12 )
          goto LABEL_32;
        v12 += 3;
        if ( v11 + 3 <= v12 )
          v11 += 3;
      }
      sub_2A1C0(a1: (int)&a1beepWav[1]);
    }
LABEL_32:
    v4 = malloc(a1: 23712);
    sub_2D930(a1: dword_69D84, a2: 0, a3: v4, a4: 312, a5: 0, a6: 0, a7: 0, a8: 0);
    for ( i = 0; i < 3; ++i )
    {
      v8 = i + v11;
      if ( i + v11 < a1 )
      {
        v5 = sub_23920(a1: *(_DWORD *)(a2 + 4 * v8));
        v16 = *(unsigned __int8 *)(3 * *(_DWORD *)(a3 + 4 * v8) + sub_18C20(a1: *(unsigned __int8 *)(v5 + 8)) + 1);
        v9 = *(_DWORD *)(a2 + 4 * v8);
        v13 = 101 * (i % 3) + 11;
        if ( i + v11 == v12 )
          sub_2D930(a1: dword_643A8, a2: 2, a3: v4, a4: 312, a5: 101 * (i % 3) + 5, a6: 27 * (i / 3) + 14, a7: 0, a8: 0);
        sub_15B80(a1: 312 * (27 * (i / 3) + 25) + v13 + v4 - 2, a2: 312, a3: 42);
        sub_15B80(a1: v13 + v4 + 23 + 312 * (27 * (i / 3) + 25), a2: 312, a3: 43);
        v10 = (dword_69D64 / 6u) & 3;
        if ( v10 == 3 )
          v10 = 1;
        sub_5664B(
          a1: dword_60138 + *(_DWORD *)(4 * (12 * v9 + v10) + dword_60138),
          a2: v13 + v4 + 312 * (27 * (i / 3) + 9),
          a3: 24,
          a4: 24,
          a5: 312,
          a6: 0,
          a7: 0);
        sub_1FF30(
          a1: dword_643D0,
          a2: *(unsigned __int8 *)(v5 + 8) + 1,
          a3: v13 + v4 + 28 + 312 * (27 * (i / 3) + 15),
          a4: 312,
          a5: 208,
          a6: 0,
          a7: 109);
        sub_1FF30(
          a1: dword_643D0,
          a2: v16 + 161,
          a3: v13 + v4 + 36 + 312 * (27 * (i / 3) + 39),
          a4: 312,
          a5: 208,
          a6: 0,
          a7: 109);
        sub_15B80(a1: v13 + v4 - 2 + 312 * (27 * (i / 3) + 43), a2: 312, a3: 58);
        sub_17520(
          a1: v13 + v4 + 20 + 312 * (27 * (i / 3) + 43),
          a2: 312,
          a3: *(unsigned __int8 *)(v5 + 33),
          a4: 2,
          a5: 0);
      }
    }
    v7 = (dword_69D64 / 5u) & 1;
    if ( v11 != 0 )
      sub_15B80(a1: v4 + 1710, a2: 312, a3: v7 + 68);
    if ( v11 + 3 < a1 )
      sub_15B80(a1: v4 + 20118, a2: 312, a3: v7 + 70);
    sub_15BD0();
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v4 + 941, a2: 312, a3: 695368, a4: 320, a5: 304, a6: 67);
    free(a1: v4);
    while ( v17 == dword_69D64 )
      ;
    v17 = dword_69D64;
  }
  if ( v15 <= 0 )
    return -1;
  else
    return v12;
}
