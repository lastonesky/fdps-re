// sub_119E0  @0x119E0-0x11D91
// Hex-Rays decompilation, verbatim.
int __cdecl sub_119E0(int a1, int a2, int a3, int a4)
{
  int v4; // ebx
  int v5; // ebx
  int v6; // eax
  int v8; // [esp+0h] [ebp-54h]
  _BYTE *v9; // [esp+4h] [ebp-50h]
  unsigned __int8 *v10; // [esp+8h] [ebp-4Ch]
  int v11; // [esp+Ch] [ebp-48h]
  int v12; // [esp+10h] [ebp-44h]
  int v13; // [esp+10h] [ebp-44h]
  int v14; // [esp+10h] [ebp-44h]
  int v15; // [esp+14h] [ebp-40h]
  int v16; // [esp+18h] [ebp-3Ch]
  int i; // [esp+1Ch] [ebp-38h]
  int j; // [esp+1Ch] [ebp-38h]
  int v19; // [esp+20h] [ebp-34h]
  int v20; // [esp+24h] [ebp-30h]
  int v21; // [esp+24h] [ebp-30h]
  int v22; // [esp+28h] [ebp-2Ch]
  int v23; // [esp+28h] [ebp-2Ch]
  int v24; // [esp+2Ch] [ebp-28h]
  int v25; // [esp+2Ch] [ebp-28h]
  int v26; // [esp+30h] [ebp-24h]
  int v27; // [esp+30h] [ebp-24h]
  int v28; // [esp+34h] [ebp-20h]
  int v29; // [esp+38h] [ebp-1Ch]
  int v30; // [esp+3Ch] [ebp-18h]
  int v31; // [esp+40h] [ebp-14h]
  int v32; // [esp+44h] [ebp-10h]
  int v33; // [esp+48h] [ebp-Ch]

  v10 = (unsigned __int8 *)sub_2CFA0(a1: a3);
  v11 = v10[59];
  v15 = *v10;
  v16 = v10[1];
  v8 = sub_18B60(a1: v10[32] + 1);
  v9 = (_BYTE *)malloc(a1: 100);
  v19 = malloc(a1: 2048);
  sub_10B90(a1: a4);
  sub_10DE0(a1: v8, a2: v15, a3: v16, a4: v11);
  if ( sub_11460(a1: v15, a2: v16, a3: v9, a4: a1, a5: a2, a6: 0) == -1 )
  {
    sub_10B20();
    sub_10DE0(a1: v8, a2: v15, a3: v16, a4: 100);
    v12 = sub_11460(a1: v15, a2: v16, a3: v9, a4: a1, a5: a2, a6: 1);
    if ( v12 != -1 )
    {
      sub_10B20();
      sub_10B90(a1: a4);
      sub_10DE0(a1: v8, a2: v15, a3: v16, a4: v11);
      v20 = v15;
      v22 = v16;
      v24 = a1;
      v26 = a2;
      for ( i = 0; i < v12; ++i )
      {
        v28 = (unsigned __int8)v9[i];
        if ( v9[i] != 0 )
        {
          if ( v28 == 1 )
          {
            --v20;
          }
          else if ( v28 == 2 )
          {
            --v22;
          }
          else
          {
            ++v20;
          }
        }
        else
        {
          ++v22;
        }
        sub_2B790(a1: v20, a2: v22);
        if ( (unsigned __int8)byte_69D0C != 255 )
        {
          v24 = v20;
          v26 = v22;
        }
      }
      a1 = v24;
      a2 = v26;
    }
  }
  sub_10B20();
  sub_10B90(a1: a4);
  sub_10DE0(a1: v8, a2: v15, a3: v16, a4: v11);
  sub_118F0(a1: a3, a2: a4);
  v13 = sub_11DA0(a1: v19);
  v25 = a1;
  v27 = a2;
  v29 = 255;
  v33 = 255;
  for ( j = 0; j < v13; ++j )
  {
    v21 = *(unsigned __int8 *)(v19 + 2 * j);
    v23 = *(unsigned __int8 *)(2 * j + v19 + 1);
    v4 = abs(a1: v21 - a1);
    v30 = abs(a1: v23 - a2) + v4;
    v5 = abs(a1: v21 - a1);
    v6 = abs(a1: v23 - a2);
    v32 = abs(a1: v5 - v6);
    if ( v30 < v29 || v30 == v29 && v32 < v33 )
    {
      v25 = v21;
      v27 = v23;
      v29 = v30;
      v33 = v32;
    }
  }
  sub_10B20();
  sub_10B90(a1: a4);
  sub_10DE0(a1: v8, a2: v15, a3: v16, a4: v11);
  v14 = sub_11460(a1: v15, a2: v16, a3: v9, a4: v25, a5: v27, a6: 0);
  sub_10B20();
  if ( v14 != 0 )
  {
    sub_2D060(a1: a3, a2: v9, a3: v14);
    v31 = 1;
  }
  else
  {
    v31 = 0;
  }
  free(a1: v9);
  free(a1: v19);
  return v31;
}
