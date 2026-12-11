// sub_4B360  @0x4B360-0x4B465
// Hex-Rays decompilation, verbatim.
void __cdecl sub_4B360(int a1, int a2)
{
  _DWORD *v2; // eax
  int v3; // esi
  int v4; // ebx
  int v5; // edi
  int v6; // eax
  int v7; // edx
  int v8; // eax
  int v9; // edx
  int v10; // ecx
  int v11; // eax
  int v12; // edi
  int v13; // eax
  int v14; // edx
  __int64 v15; // rtt
  int v16; // [esp+0h] [ebp-14h]

  v2 = (_DWORD *)(a1 + 4 * a2);
  v3 = v2[310];
  v16 = v2[342];
  v4 = v2[358];
  v5 = v2[326];
  v6 = (*(_DWORD *)(a1 + 4 * v3 + 148) << 7) | *(_DWORD *)(a1 + 4 * v3 + 84);
  if ( v6 <= 0x2000 )
  {
    if ( v6 >= 0x2000 )
    {
      v8 = 0;
      v7 = 0;
    }
    else
    {
      v8 = 0x2000 - v6;
      v7 = -1;
    }
  }
  else
  {
    v7 = 1;
    v8 = v6 - 0x1FFF;
  }
  v9 = v5 + *(_DWORD *)(a1 + 4 * v3 + 1044) * v7;
  if ( v9 < 0 )
    v9 = 0;
  if ( v9 > 127 )
    v9 = 127;
  v10 = dword_4AEE0[v5];
  v11 = v8 * (dword_4AEE0[v9] - v10);
  v12 = v10 + ((v11 - (__CFSHL__(v11 >> 31, 13) + (v11 >> 31 << 13))) >> 13);
  if ( v3 == 9 )
  {
    v14 = v12 * v4;
    v13 = v12 * v4;
  }
  else
  {
    v13 = v12 * (v10 * v4 / dword_4AEE0[v16]);
    v14 = v13;
  }
  LODWORD(v15) = v13;
  HIDWORD(v15) = v14 >> 31;
  sub_3F096(a1: a1 + 4 * a2, a2: *(_DWORD *)(a1 + 4 * a2 + 1172), a3: v15 / v10);
}
