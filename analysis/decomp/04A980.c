// sub_4A980  @0x4A980-0x4AB1F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_4A980(_DWORD *a1)
{
  int v1; // ebp
  int v2; // edi
  _DWORD *v3; // eax
  int v4; // esi
  int v5; // ebx
  int v6; // esi
  _DWORD *v7; // eax
  int v9; // edi
  int v10; // esi
  int v11; // ebx
  _DWORD *v12; // eax
  int v13; // esi
  int v14; // [esp+0h] [ebp-18h]
  int v15; // [esp+4h] [ebp-14h]

  v1 = -1;
  v2 = 0x7FFFFFFF;
  v3 = a1 + 8;
  v4 = 8;
  ++a1[5];
  do
  {
    if ( v4 != 9 )
    {
      v5 = v3[8];
      if ( v5 != 1 && v5 != 2 && v2 > v3[88] )
      {
        v2 = v3[88];
        v1 = v4;
      }
    }
    --v4;
    --v3;
  }
  while ( v4 >= 1 );
  if ( v1 == -1 )
  {
    v6 = 8;
    v7 = a1 + 8;
    do
    {
      if ( v6 != 9 && v7[8] != 1 && v2 > v7[88] )
      {
        v2 = v7[88];
        v1 = v6;
      }
      --v6;
      --v7;
    }
    while ( v6 >= 1 );
  }
  if ( v1 == -1 )
  {
    --a1[5];
    return 0;
  }
  else
  {
    sub_47D50((int)a1, a2: v1 | 0xB0, a3: 64, a4: 0);
    v9 = a1[6];
    v15 = a1[7];
    if ( v15 != 0 )
    {
      v14 = v9 + 128;
      do
      {
        if ( *(_DWORD *)(v9 + 4) != 1 )
        {
          v10 = v9;
          do
          {
            v11 = *(_DWORD *)(v10 + 1300);
            if ( v11 != -1 && v1 == *(_DWORD *)(v9 + 4 * v11 + 144) )
            {
              sub_48410(a1: v9, a2: v11 | 0x80, a3: *(_DWORD *)(v10 + 1428), a4: 0, a5: 0);
              *(_DWORD *)(v10 + 1300) = -1;
            }
            v10 += 4;
          }
          while ( v10 != v14 );
        }
        v9 += 1748;
        --v15;
        v14 += 1748;
      }
      while ( v15 != 0 );
    }
    v12 = &a1[v1];
    v12[24] = 0;
    v13 = v12[8];
    v12[8] = 1;
    v12[72] = v13;
    v12[40] = v12[56];
    --a1[5];
    return v1 + 1;
  }
}
