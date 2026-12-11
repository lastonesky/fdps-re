// sub_23B90  @0x23B90-0x23DEF
// Hex-Rays decompilation, verbatim.
int __cdecl sub_23B90(int a1)
{
  int result; // eax
  int v2; // [esp+Ch] [ebp-28h]
  int v3; // [esp+10h] [ebp-24h]
  unsigned __int8 *v4; // [esp+14h] [ebp-20h]
  __int16 v5; // [esp+18h] [ebp-1Ch]
  __int16 v6; // [esp+1Ch] [ebp-18h]
  __int16 v7; // [esp+20h] [ebp-14h]
  int i; // [esp+24h] [ebp-10h]
  __int16 v9; // [esp+28h] [ebp-Ch]
  __int16 v10; // [esp+2Ch] [ebp-8h]
  __int16 v11; // [esp+30h] [ebp-4h]

  v2 = 80 * dword_64114 + dword_64108;
  v3 = sub_18AA0(a1);
  v4 = (unsigned __int8 *)sub_18AD0(a1);
  v5 = *(unsigned __int8 *)(v3 + 2);
  v6 = (v5 - 1) * v4[6] + *(_WORD *)(v3 + 3);
  v7 = (v5 - 1) * v4[8] + *(_WORD *)(v3 + 5);
  v9 = *(_WORD *)(v3 + 18);
  v10 = *(_WORD *)(v3 + 20);
  v11 = *(_WORD *)(v3 + 22);
  *(_BYTE *)(v2 + 5) = 0;
  *(_BYTE *)(v2 + 6) = 2;
  *(_BYTE *)(v2 + 7) = a1;
  *(_BYTE *)(v2 + 8) = a1;
  *(_BYTE *)(v2 + 9) = 0;
  *(_BYTE *)(v2 + 10) = 64;
  *(_BYTE *)(v2 + 11) = *(_BYTE *)(v3 + 12);
  *(_BYTE *)(v2 + 12) = 64;
  *(_BYTE *)(v2 + 13) = *(_BYTE *)(v3 + 13);
  for ( i = 0; i < 4; ++i )
  {
    if ( *(unsigned __int8 *)(i + v3 + 14) == 255 )
      *(_BYTE *)(v2 + 2 * i + 14) = 0x80;
    else
      *(_BYTE *)(v2 + 2 * i + 14) = 0;
    *(_BYTE *)(2 * i + v2 + 15) = *(_BYTE *)(i + v3 + 14);
  }
  *(_BYTE *)(v2 + 22) = 0x80;
  *(_BYTE *)(v2 + 24) = 0x80;
  memmove(a1: v2 + 26, a2: v3 + 8, a3: 4);
  *(_BYTE *)(v2 + 30) = 0;
  *(_BYTE *)(v2 + 31) = *(_BYTE *)v3;
  *(_BYTE *)(v2 + 32) = *(_BYTE *)(v3 + 1);
  *(_BYTE *)(v2 + 33) = v5;
  memset(a1: v2 + 34, a2: 0, a3: 6);
  *(_BYTE *)(v2 + 49) = -1;
  *(_WORD *)(v2 + 55) = *v4 * v5 + v9;
  *(_WORD *)(v2 + 57) = v4[2] * v5 + v10;
  *(_BYTE *)(v2 + 59) = *(_BYTE *)(v3 + 7);
  *(_BYTE *)(v2 + 60) = 0;
  *(_WORD *)(v2 + 62) = v5 * v4[4] + v11;
  *(_WORD *)(v2 + 64) = v6;
  *(_WORD *)(v2 + 66) = v6;
  *(_WORD *)(v2 + 68) = v7;
  *(_WORD *)(v2 + 70) = v7;
  result = sub_23A90(a1: dword_64114);
  ++dword_64114;
  return result;
}
