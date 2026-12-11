// sub_23280  @0x23280-0x237F7
// Hex-Rays decompilation, verbatim.
int __cdecl sub_23280(int a1, int a2, char a3)
{
  int v3; // eax
  int v4; // ebx
  int v5; // ebx
  int v6; // eax
  unsigned __int8 *v7; // eax
  int result; // eax
  unsigned int v9; // [esp+4h] [ebp-5Ch]
  char v10; // [esp+8h] [ebp-58h]
  char v11; // [esp+Ch] [ebp-54h]
  int v12; // [esp+14h] [ebp-4Ch]
  int v13; // [esp+18h] [ebp-48h]
  int k; // [esp+20h] [ebp-40h]
  __int16 v15; // [esp+24h] [ebp-3Ch]
  __int16 v16; // [esp+28h] [ebp-38h]
  __int16 v17; // [esp+2Ch] [ebp-34h]
  char v18; // [esp+30h] [ebp-30h]
  int v19; // [esp+34h] [ebp-2Ch]
  __int16 v20; // [esp+38h] [ebp-28h]
  int j; // [esp+3Ch] [ebp-24h]
  int i; // [esp+40h] [ebp-20h]
  int v23; // [esp+44h] [ebp-1Ch]
  int v24; // [esp+48h] [ebp-18h]
  signed int v25; // [esp+4Ch] [ebp-14h]
  __int16 v26; // [esp+50h] [ebp-10h]
  __int16 v27; // [esp+54h] [ebp-Ch]
  int v28; // [esp+58h] [ebp-8h]
  int v29; // [esp+5Ch] [ebp-4h]

  v25 = 255;
  if ( dword_60150 != 0 )
    dword_69CD8 = realloc(a1: dword_69CD8, a2: 80 * (dword_60150 + 1));
  else
    dword_69CD8 = malloc(a1: 80);
  v12 = sub_2CFA0(a1: dword_60150);
  v3 = dword_60140 + 6 * a1;
  v23 = *(__int16 *)(v3 + 11);
  v24 = *(__int16 *)(v3 + 13);
  sub_10B20();
  sub_10B90(a1: 0);
  sub_10B90(a1: 1);
  v28 = *(__int16 *)dword_60144;
  v29 = *(__int16 *)(dword_60144 + 2);
  if ( a3 != 0 )
  {
    v10 = v23;
    v11 = v24;
  }
  else
  {
    for ( i = 0; i < v29; ++i )
    {
      for ( j = 0; j < v28; ++j )
      {
        if ( (*(_BYTE *)(dword_60144 + 2 * (j + v28 * i) + 4) & 0x40) == 0 )
        {
          v4 = abs(a1: j - v23);
          if ( (int)(v4 + abs(a1: i - v24)) <= v25 )
          {
            sub_2B790(a1: j, a2: i);
            if ( (unsigned __int8)byte_69D09 < 5u )
            {
              v5 = abs(a1: j - v23);
              v25 = abs(a1: i - v24) + v5;
              v10 = j;
              v11 = i;
            }
          }
        }
      }
    }
  }
  sub_10B20();
  v13 = dword_6013C + 26 * a1 + 131;
  v9 = *(unsigned __int8 *)(dword_6013C + 26 * a1 + 132);
  v15 = *(unsigned __int8 *)(dword_6013C + 26 * a1 + 135);
  v18 = *(_BYTE *)v13;
  if ( v9 < 0x3C )
  {
    v19 = sub_18AA0(a1: v9);
    v7 = (unsigned __int8 *)sub_18AD0(a1: v9);
    v16 = (v15 - 1) * v7[6] + *(_WORD *)(v19 + 3);
    v17 = v7[8] * (v15 - 1) + *(_WORD *)(v19 + 5);
    v26 = *(_WORD *)(v19 + 18);
    v27 = *(_WORD *)(v19 + 20);
    v20 = *(_WORD *)(v19 + 22);
    *(_BYTE *)(v12 + 31) = *(_BYTE *)v19;
    *(_BYTE *)(v12 + 32) = *(_BYTE *)(v19 + 1);
    *(_WORD *)(v12 + 55) = v15 * *v7 + v26;
    *(_WORD *)(v12 + 57) = v15 * v7[2] + v27;
    *(_BYTE *)(v12 + 59) = *(_BYTE *)(v19 + 7);
    *(_WORD *)(v12 + 62) = v15 * v7[4] + v20;
  }
  else
  {
    v6 = sub_18B00(a1: v9 - 60);
    v16 = *(_WORD *)(v6 + 2) * v15;
    v17 = *(unsigned __int8 *)(v6 + 4) * v15;
    *(_BYTE *)(v12 + 31) = *(_BYTE *)v6;
    *(_BYTE *)(v12 + 32) = *(_BYTE *)(v6 + 1);
    *(_WORD *)(v12 + 55) = *(unsigned __int8 *)(v6 + 5) * v15;
    *(_WORD *)(v12 + 57) = *(unsigned __int8 *)(v6 + 6) * v15;
    *(_WORD *)(v12 + 62) = *(unsigned __int8 *)(v6 + 7) * v15;
    *(_BYTE *)(v12 + 59) = *(_BYTE *)(v6 + 8);
  }
  *(_BYTE *)v12 = v10;
  *(_BYTE *)(v12 + 1) = v11;
  *(_BYTE *)(v12 + 2) = sub_23020(a1: v9, a2);
  *(_BYTE *)(v12 + 3) = 0;
  *(_BYTE *)(v12 + 4) = 0;
  *(_BYTE *)(v12 + 5) = 0;
  *(_BYTE *)(v12 + 6) = v18;
  *(_BYTE *)(v12 + 7) = v9;
  *(_BYTE *)(v12 + 8) = v9;
  *(_BYTE *)(v12 + 9) = 0;
  if ( *(unsigned __int8 *)(v13 + 5) == 255 )
  {
    *(_BYTE *)(v12 + 10) = 64;
    *(_BYTE *)(v12 + 11) = *(_BYTE *)(v13 + 6);
    *(_BYTE *)(v12 + 12) = 0x80;
  }
  else
  {
    *(_BYTE *)(v12 + 10) = 64;
    *(_BYTE *)(v12 + 11) = *(_BYTE *)(v13 + 5);
    *(_BYTE *)(v12 + 12) = 64;
    *(_BYTE *)(v12 + 13) = *(_BYTE *)(v13 + 6);
  }
  for ( k = 0; k < 6; ++k )
  {
    if ( *(unsigned __int8 *)(k + v13 + 7) == 255 )
      *(_BYTE *)(v12 + 2 * k + 14) = 0x80;
    else
      *(_BYTE *)(v12 + 2 * k + 14) = 0;
    *(_BYTE *)(2 * k + v12 + 15) = *(_BYTE *)(k + v13 + 7);
  }
  memset(a1: v12 + 34, a2: 0, a3: 6);
  memmove(a1: v12 + 26, a2: v13 + 13, a3: 4);
  *(_BYTE *)(v12 + 30) = *(_BYTE *)(v13 + 25);
  *(_BYTE *)(v12 + 33) = v15;
  *(_BYTE *)(v12 + 49) = *(_BYTE *)(v13 + 22);
  *(_WORD *)(v12 + 50) = *(_WORD *)(v13 + 23);
  *(_BYTE *)(v12 + 52) = *(_BYTE *)(v13 + 17);
  *(_BYTE *)(v12 + 53) = *(_BYTE *)(v13 + 18);
  *(_BYTE *)(v12 + 54) = *(_BYTE *)(v13 + 19);
  *(_BYTE *)(v12 + 61) = *(_BYTE *)(v13 + 20);
  if ( *(_BYTE *)(v12 + 6) == 2 )
    *(_BYTE *)(v12 + 60) = 0;
  else
    *(_BYTE *)(v12 + 60) = -1;
  *(_WORD *)(v12 + 64) = v16;
  *(_WORD *)(v12 + 66) = v16;
  *(_WORD *)(v12 + 68) = v17;
  *(_WORD *)(v12 + 70) = v17;
  result = sub_24D40(a1: dword_60150);
  ++dword_60150;
  return result;
}
