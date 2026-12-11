// sub_162F0  @0x162F0-0x16825
// Hex-Rays decompilation, verbatim.
int __cdecl sub_162F0(int a1, int a2)
{
  int v2; // eax
  int v4; // [esp+24h] [ebp-80h]
  int v5; // [esp+50h] [ebp-54h]
  int v6; // [esp+5Ch] [ebp-48h]
  int v7; // [esp+64h] [ebp-40h]
  int v8; // [esp+68h] [ebp-3Ch]
  int v9; // [esp+6Ch] [ebp-38h]
  int v10; // [esp+70h] [ebp-34h]
  int v11; // [esp+74h] [ebp-30h]
  int v12; // [esp+78h] [ebp-2Ch]
  int v13; // [esp+7Ch] [ebp-28h]
  int v14; // [esp+80h] [ebp-24h]
  int v15; // [esp+84h] [ebp-20h]
  int v16; // [esp+88h] [ebp-1Ch]
  int v17; // [esp+8Ch] [ebp-18h]
  int v18; // [esp+90h] [ebp-14h]
  int v19; // [esp+94h] [ebp-10h]
  int v20; // [esp+98h] [ebp-Ch]
  int v21; // [esp+9Ch] [ebp-8h]
  int v22; // [esp+A0h] [ebp-4h]

  if ( byte_60070 != 0 )
    dword_63FB0 = a1;
  v6 = sub_2CFA0(a1);
  v7 = *(__int16 *)(v6 + 64);
  v8 = *(__int16 *)(v6 + 66);
  v9 = *(__int16 *)(v6 + 68);
  v10 = *(__int16 *)(v6 + 70);
  v11 = *(unsigned __int8 *)(v6 + 33);
  v13 = *(__int16 *)(v6 + 72);
  v14 = *(__int16 *)(v6 + 74);
  v16 = *(__int16 *)(v6 + 76);
  v15 = *(__int16 *)(v6 + 78);
  v18 = *(__int16 *)(v6 + 62);
  v17 = *(unsigned __int8 *)(v6 + 59);
  v20 = *(unsigned __int8 *)(v6 + 8);
  v19 = *(unsigned __int8 *)(v6 + 7);
  v21 = *(unsigned __int8 *)(v6 + 32);
  v22 = *(unsigned __int8 *)(v6 + 31);
  v12 = *(unsigned __int8 *)(v6 + 60);
  if ( v12 == 255 )
    v12 = 1000;
  if ( byte_60070 != 0 )
    v2 = *(_DWORD *)(dword_60138 + 48 * a1);
  else
    v2 = *(_DWORD *)(dword_60138 + 48 * *(unsigned __int8 *)(v6 + 2));
  sub_5664B(a1: dword_60138 + v2, a2: a2 + 3361, a3: 24, a4: 24, a5: 320, a6: 0, a7: 0);
  if ( v7 != v8 )
    dword_6000C = 3;
  sub_17520(a1: a2 + 39128, a2: 320, a3: v7, a4: 4, a5: 0);
  dword_6000C = 0;
  sub_17520(a1: a2 + 39157, a2: 320, a3: v8, a4: 4, a5: 0);
  if ( v9 != v10 )
    dword_6000C = 3;
  sub_17520(a1: a2 + 45208, a2: 320, a3: v9, a4: 4, a5: 0);
  dword_6000C = 0;
  sub_17520(a1: a2 + 45237, a2: 320, a3: v10, a4: 4, a5: 0);
  sub_17520(a1: a2 + 49662, a2: 320, a3: v11, a4: 2, a5: 0);
  sub_17520(a1: a2 + 52536, a2: 320, a3: v12, a4: 3, a5: 0);
  sub_17520(a1: a2 + 49718, a2: 320, a3: v17, a4: 2, a5: 0);
  v5 = a2 + 37782;
  if ( v8 > 0 )
    sub_17730(a1: v5, a2: 320, a3: 1, a4: (v8 + 117 * v7 - 1) / v8);
  else
    sub_17730(a1: v5, a2: 320, a3: 1, a4: 0);
  v4 = a2 + 43862;
  if ( v10 > 0 )
    sub_17730(a1: v4, a2: 320, a3: 2, a4: (v10 + 117 * v9 - 1) / v10);
  else
    sub_17730(a1: v4, a2: 320, a3: 2, a4: 0);
  dword_6000C = *(_BYTE *)(v6 + 36) != 0;
  sub_17520(a1: a2 + 58296, a2: 320, a3: v16, a4: 3, a5: 0);
  sub_17520(a1: a2 + 55416, a2: 320, a3: v15, a4: 3, a5: 0);
  sub_17520(a1: a2 + 52592, a2: 320, a3: v18, a4: 3, a5: 0);
  dword_6000C = *(_BYTE *)(v6 + 34) != 0;
  sub_17520(a1: a2 + 55472, a2: 320, a3: v13, a4: 3, a5: 0);
  dword_6000C = *(_BYTE *)(v6 + 35) != 0;
  sub_17520(a1: a2 + 58352, a2: 320, a3: v14, a4: 3, a5: 0);
  dword_6000C = 0;
  sub_177C0(a1: a2 + 1299, a2: 320, a3: v19);
  sub_1FF30(a1: dword_643D0, a2: v20 + 1, a3: a2 + 1801, a4: 320, a5: 208, a6: 0, a7: 109);
  sub_1FF30(a1: dword_643D0, a2: v21 + 161, a3: a2 + 7552, a4: 320, a5: 208, a6: 0, a7: 109);
  return sub_1FF30(a1: dword_643D0, a2: v22 + 151, a3: a2 + 7623, a4: 320, a5: 208, a6: 0, a7: 109);
}
