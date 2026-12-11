// sub_4B490  @0x4B490-0x4B891
// Hex-Rays decompilation, verbatim.
int __usercall sub_4B490@<eax>(int a1@<ecx>, int a2@<ebx>, int a3, int a4, char a5, unsigned int a6, int a7)
{
  int v7; // edi
  unsigned int v8; // esi
  int v9; // edx
  int v10; // ebp
  int k; // esi
  int v12; // eax
  int v13; // edx
  int v14; // eax
  int j; // esi
  int v16; // eax
  int v17; // edx
  int v18; // eax
  int m; // esi
  int v20; // ebp
  int v21; // eax
  int v22; // eax
  int i; // esi
  int v24; // eax
  int v25; // edx
  int v26; // eax
  int ii; // esi
  int v28; // eax
  unsigned int v29; // edx
  int jj; // eax
  int v31; // ebp
  int v32; // eax
  int v33; // eax
  int n; // esi
  int *v36; // ebp
  int v37; // eax
  int v38; // eax
  int v39; // [esp+0h] [ebp-14h]
  int v40; // [esp+4h] [ebp-10h]

  v7 = *(_DWORD *)(a3 + 432);
  v8 = a5 & 0xF0;
  v9 = a5 & 0xF;
  v40 = v9;
  if ( v8 == 176 || v8 == 192 || v8 == 224 )
  {
    v9 = a7;
    a2 = a6;
    sub_4B108(a1: v7 + 20, a2: a5, a3: a6, a4: a7);
  }
  if ( v8 == 144 && a7 == 0 )
    v8 = 128;
  v10 = v7 + 4 * v40;
  if ( v8 >= 0xB0 )
  {
    if ( v8 > 0xB0 )
    {
      if ( v8 >= 0xC0 )
      {
        if ( v8 <= 0xC0 )
        {
          *(_DWORD *)(v10 + 1108) = sub_4B2BD(a1: *(_DWORD **)(v7 + 8), a2: *(_DWORD *)(v10 + 404), a3: a6);
        }
        else if ( v8 == 224 )
        {
          for ( i = 0; i < *(_DWORD *)(v7 + 1236); ++i )
          {
            v24 = v7 + 4 * i;
            v25 = *(_DWORD *)(v24 + 1240);
            if ( v25 == v40 )
            {
              sub_3F26E(a1: v24, a2: v25, a3: a2, a4: *(_DWORD *)(v24 + 1172), a5: *(_DWORD *)(v24 + 1172));
              if ( v26 == 4 )
                sub_4B360(a1: v7, a2: i);
            }
          }
        }
      }
      return 0;
    }
    if ( a6 < 7 )
    {
      if ( a6 == 6 )
      {
        for ( j = 0; j < *(_DWORD *)(v7 + 1236); ++j )
        {
          v16 = v7 + 4 * j;
          v17 = *(_DWORD *)(v16 + 1240);
          if ( v17 == v40 )
          {
            sub_3F26E(a1: v16, a2: v17, a3: 6, a4: *(_DWORD *)(v16 + 1172), a5: *(_DWORD *)(v16 + 1172));
            if ( v18 == 4 )
              sub_4B360(a1: v7, a2: j);
          }
        }
      }
      return 0;
    }
    if ( a6 <= 7 )
    {
LABEL_26:
      for ( k = 0; k < *(_DWORD *)(v7 + 1236); ++k )
      {
        v12 = v7 + 4 * k;
        v13 = *(_DWORD *)(v12 + 1240);
        if ( v13 == v40 )
        {
          sub_3F26E(a1: v12, a2: v13, a3: a6, a4: *(_DWORD *)(v12 + 1172), a5: *(_DWORD *)(v12 + 1172));
          if ( v14 == 4 )
            sub_4B2F0(a1: v7, a2: k);
        }
      }
      return 0;
    }
    if ( a6 >= 0xA )
    {
      if ( a6 > 0xB )
      {
        if ( a6 == 123 )
        {
          for ( m = 0; m < *(_DWORD *)(v7 + 1236); ++m )
          {
            v20 = v7 + 4 * m;
            v21 = *(_DWORD *)(v20 + 1240);
            if ( v21 == v40 )
            {
              sub_3F26E(a1: v21, a2: v9, a3: *(_DWORD *)(v20 + 1172), a4: a1, a5: *(_DWORD *)(v20 + 1172));
              if ( v22 == 4 )
              {
                a1 = *(_DWORD *)(v20 + 1172);
                sub_3F029(a1: 4, a2: a1);
              }
            }
          }
        }
        return 0;
      }
      goto LABEL_26;
    }
    return 0;
  }
  if ( v8 < 0x80 )
    return 0;
  if ( v8 <= 0x80 )
  {
    if ( v40 != 9 )
    {
      for ( n = 0; n < *(_DWORD *)(v7 + 1236); ++n )
      {
        v36 = (int *)(v7 + 4 * n);
        if ( v36[310] == v40 )
        {
          v37 = v36[326];
          if ( v37 == a6 )
          {
            sub_3F26E(a1: v37, a2: v9, a3: a2, a4: v36[293], a5: v36[293]);
            if ( v38 == 4 )
            {
              sub_3F029(a1: 4, a2: v36[293]);
              return 1;
            }
          }
        }
      }
    }
    return 0;
  }
  if ( v8 != 144 )
    return 0;
  if ( v40 == 9 )
  {
    a1 = a6;
    *(_DWORD *)(v10 + 1108) = sub_4B2BD(a1: *(_DWORD **)(v7 + 8), a2: 127, a3: a6);
  }
  if ( *(_DWORD *)(v7 + 4 * v40 + 1108) == 0 )
    return 0;
  for ( ii = 0; ii < *(_DWORD *)(v7 + 1236); ++ii )
  {
    sub_3F26E(a1: ii, a2: *(_DWORD *)(v7 + 4 * ii + 1172), a3: a2, a4: a1, a5: *(_DWORD *)(v7 + 4 * ii + 1172));
    if ( v28 == 2 )
      break;
  }
  if ( ii == *(_DWORD *)(v7 + 1236) )
  {
    v29 = 0xFFFFFFFF;
    for ( jj = 0; jj < *(_DWORD *)(v7 + 1236); ++jj )
    {
      v31 = v7 + 4 * jj;
      if ( v29 >= *(_DWORD *)(v31 + 1560) )
      {
        v29 = *(_DWORD *)(v31 + 1560);
        ii = jj;
      }
    }
    sub_3F029(a1: ii, a2: *(_DWORD *)(v7 + 4 * ii + 1172));
  }
  *(_DWORD *)(v7 + 4 * ii + 1240) = v40;
  *(_DWORD *)(v7 + 4 * ii + 1304) = a6;
  v39 = v7 + 4 * v40;
  *(_DWORD *)(v7 + 4 * ii + 1368) = *(_DWORD *)(*(_DWORD *)(v39 + 1108) + 8);
  *(_DWORD *)(v7 + 4 * ii + 1432) = *(_DWORD *)(*(_DWORD *)(v39 + 1108) + 28);
  *(_DWORD *)(v7 + 4 * ii + 1496) = a7;
  v32 = *(_DWORD *)(v7 + 1624);
  *(_DWORD *)(v7 + 1624) = v32 + 1;
  *(_DWORD *)(v7 + 4 * ii + 1560) = v32;
  sub_3EC6B(a1: v32, a2: *(_DWORD *)(v7 + 4 * ii + 1172));
  sub_3EE60(
    a1: *(_DWORD *)(v39 + 1108),
    a2: *(_DWORD *)(v7 + 4 * ii + 1172),
    a3: *(_DWORD *)(*(_DWORD *)(v39 + 1108) + 20),
    a4: *(_DWORD *)(*(_DWORD *)(v39 + 1108) + 24));
  sub_3EDDE(
    a1: *(_DWORD *)(v39 + 1108),
    a2: *(_DWORD *)(v7 + 4 * ii + 1172),
    a3: *(_DWORD *)(*(_DWORD *)(v39 + 1108) + 12) + *(_DWORD *)(v7 + 8),
    a4: *(_DWORD *)(*(_DWORD *)(v39 + 1108) + 16));
  sub_4B360(a1: v7, a2: ii);
  sub_4B2F0(a1: v7, a2: ii);
  sub_3EEE2(a1: v33, a2: *(_DWORD *)(v7 + 4 * ii + 1172));
  return 1;
}
