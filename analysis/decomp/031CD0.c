// sub_31CD0  @0x31CD0-0x320D6
// Hex-Rays decompilation, verbatim.
int __cdecl sub_31CD0(int a1, int a2, int a3, int a4)
{
  int v4; // ebx
  int result; // eax
  int *v6; // [esp+0h] [ebp-4Ch] BYREF
  int v7; // [esp+4h] [ebp-48h]
  char *v8; // [esp+8h] [ebp-44h]
  int v9; // [esp+Ch] [ebp-40h]
  int v10; // [esp+10h] [ebp-3Ch]
  int i; // [esp+14h] [ebp-38h]
  int v12; // [esp+18h] [ebp-34h]
  int v13; // [esp+1Ch] [ebp-30h]
  int v14; // [esp+20h] [ebp-2Ch]
  int v15; // [esp+24h] [ebp-28h]
  int v16; // [esp+28h] [ebp-24h]
  int v17; // [esp+2Ch] [ebp-20h]
  int v18; // [esp+30h] [ebp-1Ch]
  int v19; // [esp+34h] [ebp-18h]
  int v20; // [esp+38h] [ebp-14h]
  int v21; // [esp+3Ch] [ebp-10h]
  int v22; // [esp+40h] [ebp-Ch]
  int v23; // [esp+44h] [ebp-8h]
  int v24; // [esp+48h] [ebp-4h]

  v6 = dword_653F0;
  v8 = byte_643F0;
  v17 = dword_60174[a2];
  v18 = dword_6018C[a2];
  v19 = dword_60174[a3];
  v20 = dword_6018C[a3];
  v14 = v19 - v17;
  v15 = v20 - v18;
  v4 = abs(a1: v19 - v17);
  result = abs(a1: v20 - v18);
  if ( v4 <= result )
  {
    if ( v15 <= 0 )
      v16 = 2;
    else
      v16 = 0;
  }
  else if ( v14 <= 0 )
  {
    v16 = 1;
  }
  else
  {
    v16 = 3;
  }
  for ( i = 0; i < 6; ++i )
  {
    v9 = dword_60138 + *(_DWORD *)(dword_60138 + 12 * v16 + 48 * dword_601A4);
    v10 = malloc(a1: 64000);
    memmove(a1: v10, a2: a1, a3: 64000);
    v12 = v17 - i * (v17 - v19) / 5;
    v13 = v18 - i * (v18 - v20) / 5;
    sub_5664B(a1: v9, a2: v12 + v10 + 320 * v13, a3: 24, a4: 24, a5: 320, a6: 0, a7: 0);
    sub_2D930(a1: a4, a2: 6, a3: v10, a4: 320, a5: 3, a6: 174, a7: 0, a8: 0);
    v23 = 4 * (6 - i);
    v22 = 12 * (6 - i);
    v21 = 262156 * (6 - i);
    if ( i < 3 )
      sub_2D930(a1: a4, a2, a3: v10, a4: 320, a5: (72 - v22) / 2 + 3, a6: (24 - v23) / 2 + 174, a7: v21, a8: 4);
    v23 = 4 * i + 4;
    v22 = 12 * (i + 1);
    v21 = (v23 << 16) + v22;
    if ( i > 2 )
      sub_2D930(a1: a4, a2: a3, a3: v10, a4: 320, a5: (72 - v22) / 2 + 3, a6: (24 - v23) / 2 + 174, a7: v21, a8: 4);
    if ( i > 0 )
    {
      v7 = 8;
      v12 = v17 - (i - 1) * (v17 - v19) / 5;
      v13 = v18 - (v18 - v20) * (i - 1) / 5;
      sub_5664B(a1: v9, a2: v12 + v10 + 320 * v13, a3: 24, a4: 24, a5: 320, a6: (int)&v6, a7: 9);
    }
    if ( i > 1 && i < 5 )
    {
      v7 = 12;
      v12 = v17 - (i - 2) * (v17 - v19) / 5;
      v13 = v18 - (v18 - v20) * (i - 2) / 5;
      sub_5664B(a1: v9, a2: v12 + v10 + 320 * v13, a3: 24, a4: 24, a5: 320, a6: (int)&v6, a7: 9);
    }
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    memmove(a1: 655360, a2: v10, a3: 64000);
    while ( v24 == dword_69D64 )
      ;
    v24 = dword_69D64;
    free(a1: v10);
    result = i;
  }
  return result;
}
