// sub_32FA0  @0x32FA0-0x332DF
// Hex-Rays decompilation, verbatim.
unsigned int __cdecl sub_32FA0(int a1, int a2, int a3, int a4)
{
  unsigned int result; // eax
  int v5; // [esp+0h] [ebp-2Ch] BYREF
  int v6; // [esp+4h] [ebp-28h]
  int v7; // [esp+8h] [ebp-24h]
  int v8; // [esp+Ch] [ebp-20h]
  _DWORD v9[3]; // [esp+10h] [ebp-1Ch] BYREF
  int v10; // [esp+1Ch] [ebp-10h]
  int v11; // [esp+20h] [ebp-Ch]
  unsigned int v12; // [esp+24h] [ebp-8h]
  int v13; // [esp+28h] [ebp-4h]

  v10 = sub_23920(a1: a3);
  v12 = (dword_69D64 / 6u) & 3;
  if ( v12 == 3 )
    v12 = 1;
  v12 += 12 * a3;
  sub_15B80(a1: a1 + 17 * a2 - 2, a2, a3: 42);
  sub_15B80(a1: a1 + 17 * a2 + 23, a2, a3: 43);
  v11 = dword_60138 + *(_DWORD *)(dword_60138 + 4 * v12);
  if ( dword_69CF4 >= 23 && *(_BYTE *)(v10 + 8) == 1 )
  {
    v9[0] = dword_653F0;
    v9[1] = 10;
    v9[2] = byte_643F0;
    sub_5664B(a1: v11, a2: a1, a3: 24, a4: 24, a5: a2, a6: (int)v9, a7: 9);
  }
  else
  {
    sub_5664B(a1: v11, a2: a1, a3: 24, a4: 24, a5: a2, a6: 0, a7: 0);
  }
  sub_332E0(a1: a3, a2: a4, a3: &v5);
  sub_1FF30(
    a1: dword_643D0,
    a2: *(unsigned __int8 *)(v10 + 8) + 1,
    a3: a1 + 9 * a2 + 30,
    a4: 312,
    a5: 208,
    a6: 0,
    a7: 109);
  if ( sub_25FB0(a1: a3, a2: a4) == 0 )
    return sub_1FF30(a1: dword_643D0, a2: 503, a3: a1 + 35 * a2 + 14, a4: a2, a5: 43, a6: 0, a7: 109);
  sub_15B80(a1: a1 + 34 * a2 + 4, a2, a3: 44);
  v13 = *(__int16 *)(v10 + 78);
  if ( v13 <= v8 )
  {
    if ( v13 >= v8 )
      dword_6000C = 0;
    else
      dword_6000C = 3;
  }
  else
  {
    dword_6000C = 2;
  }
  sub_17520(a1: a1 + 34 * a2 + 26, a2, a3: v8, a4: 3, a5: 0);
  v13 = *(__int16 *)(v10 + 76);
  if ( v13 <= v7 )
  {
    if ( v13 >= v7 )
      dword_6000C = 0;
    else
      dword_6000C = 3;
  }
  else
  {
    dword_6000C = 2;
  }
  sub_17520(a1: a1 + 43 * a2 + 26, a2, a3: v7, a4: 3, a5: 0);
  sub_15B80(a1: a1 + 34 * a2 + 51, a2, a3: 47);
  v13 = *(__int16 *)(v10 + 72);
  if ( v13 <= v5 )
  {
    if ( v13 >= v5 )
      dword_6000C = 0;
    else
      dword_6000C = 3;
  }
  else
  {
    dword_6000C = 2;
  }
  sub_17520(a1: a1 + 34 * a2 + 73, a2, a3: v5, a4: 3, a5: 0);
  v13 = *(__int16 *)(v10 + 74);
  if ( v13 <= v6 )
  {
    if ( v13 >= v6 )
      dword_6000C = 0;
    else
      dword_6000C = 3;
  }
  else
  {
    dword_6000C = 2;
  }
  result = sub_17520(a1: a1 + 43 * a2 + 73, a2, a3: v6, a4: 3, a5: 0);
  dword_6000C = 0;
  return result;
}
