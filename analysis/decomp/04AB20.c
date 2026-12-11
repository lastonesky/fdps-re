// sub_4AB20  @0x4AB20-0x4AC47
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_4AB20(_DWORD *a1, int a2)
{
  _DWORD *result; // eax
  int v3; // edi
  int v4; // esi
  int v5; // ecx
  int v6; // esi
  int v7; // [esp+0h] [ebp-18h]
  int v8; // [esp+4h] [ebp-14h]
  int v9; // [esp+8h] [ebp-10h]

  v9 = a2 - 1;
  result = &a1[a2 - 1];
  if ( result[8] == 1 )
  {
    ++a1[5];
    result[8] = result[72];
    result[56] = result[40];
    sub_47D50((int)a1, a2: v9 | 0xB0, a3: 64, a4: 0);
    v3 = a1[6];
    v8 = a1[7];
    if ( v8 != 0 )
    {
      v7 = v3 + 128;
      do
      {
        if ( *(_DWORD *)(v3 + 4) != 1 )
        {
          v4 = v3;
          do
          {
            v5 = *(_DWORD *)(v4 + 1300);
            if ( v5 != -1 && v9 == *(_DWORD *)(v3 + 4 * v5 + 144) )
            {
              sub_48410(a1: v3, a2: v5 | 0x80, a3: *(_DWORD *)(v4 + 1428), a4: 0, a5: 0);
              *(_DWORD *)(v4 + 1300) = -1;
            }
            v4 += 4;
          }
          while ( v4 != v7 );
        }
        v3 += 1748;
        --v8;
        v7 += 1748;
      }
      while ( v8 != 0 );
    }
    v6 = a1[v9 + 40];
    if ( v6 != 0 && *(_DWORD *)(v6 + 4) != 1 )
      sub_489E0(a1: v6, a2: v9);
    --a1[5];
    return a1;
  }
  return result;
}
