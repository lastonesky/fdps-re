// sub_45CC0  @0x45CC0-0x45F32
// Hex-Rays decompilation, verbatim.
int *__cdecl sub_45CC0(int a1)
{
  int v1; // edx
  int v2; // esi
  int v3; // eax
  int v4; // ecx
  int v5; // edx
  int *result; // eax
  int v7; // edx
  int v8; // esi
  int v9; // ecx
  int v10; // edi
  int v11; // ebx
  int v12; // edi
  int v13; // ebx
  int v14; // edi
  int v15; // ebx
  int v16; // edi
  int v17; // ebx
  int v18; // edx
  int v19; // ebx
  int v20; // edx
  int v21; // ecx
  int v22; // edi
  int v23; // ebx
  int v24; // edx
  int v25; // [esp+8h] [ebp-20h]
  int v26; // [esp+Ch] [ebp-1Ch]

  v1 = *(_DWORD *)(a1 + 64);
  if ( v1 <= 127 )
  {
    if ( v1 < 0 )
      *(_DWORD *)(a1 + 64) = 0;
  }
  else
  {
    *(_DWORD *)(a1 + 64) = 127;
  }
  v2 = *(_DWORD *)(a1 + 68);
  if ( v2 <= 127 )
  {
    if ( v2 < 0 )
      *(_DWORD *)(a1 + 68) = 0;
  }
  else
  {
    *(_DWORD *)(a1 + 68) = 127;
  }
  v3 = *(_DWORD *)(a1 + 64);
  v4 = *(_DWORD *)(a1 + 68);
  v26 = v3;
  if ( v3 != 0 )
    v26 = v3 + 1;
  v5 = *(_DWORD *)(*(_DWORD *)a1 + 24);
  if ( v5 == 2 || v5 == 3 )
  {
    result = (int *)(a1 + 72);
    v7 = a1 + 1096;
    v8 = (unsigned __int8)byte_61018[127 - v4];
    v9 = (unsigned __int8)byte_61018[v4];
    v25 = v26 << 8;
    if ( (*(_BYTE *)(a1 + 56) & 1) != 0 )
    {
      v10 = 0;
      v11 = 0;
      do
      {
        *result = (v8 * (v11 >> 7)) >> 7;
        v7 += 4;
        ++result;
        *(_DWORD *)(v7 - 4) = (v9 * (v11 >> 7)) >> 7;
        v10 += 256;
        v11 += v25;
      }
      while ( v10 < 0x8000 );
      v12 = -32768;
      v13 = -32768 * v26;
      do
      {
        *result = (v8 * (v13 >> 7)) >> 7;
        v7 += 4;
        ++result;
        *(_DWORD *)(v7 - 4) = (v9 * (v13 >> 7)) >> 7;
        v12 += 256;
        v13 += v26 << 8;
      }
      while ( v12 < 0 );
    }
    else
    {
      v14 = -32768;
      v15 = -32768 * v26;
      do
      {
        *result = (v8 * (v15 >> 7)) >> 7;
        v7 += 4;
        ++result;
        *(_DWORD *)(v7 - 4) = (v9 * (v15 >> 7)) >> 7;
        v14 += 256;
        v15 += v25;
      }
      while ( v14 < 0x8000 );
    }
  }
  else
  {
    result = (int *)(a1 + 72);
    if ( (*(_BYTE *)(a1 + 56) & 1) != 0 )
    {
      v16 = 0;
      v17 = 0;
      do
      {
        ++result;
        v16 += 256;
        v18 = v17 >> 7;
        v17 += v26 << 8;
        *(result - 1) = v18;
      }
      while ( v16 < 0x8000 );
      v19 = -32768;
      v20 = -32768 * v26;
      do
      {
        ++result;
        v19 += 256;
        v21 = v20 >> 7;
        v20 += v26 << 8;
        *(result - 1) = v21;
      }
      while ( v19 < 0 );
    }
    else
    {
      v22 = -32768;
      v23 = -32768 * v26;
      do
      {
        ++result;
        v22 += 256;
        v24 = v23 >> 7;
        v23 += v26 << 8;
        *(result - 1) = v24;
      }
      while ( v22 < 0x8000 );
    }
  }
  return result;
}
