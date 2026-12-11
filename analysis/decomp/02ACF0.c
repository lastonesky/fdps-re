// sub_2ACF0  @0x2ACF0-0x2AF34
// Hex-Rays decompilation, verbatim.
void __cdecl sub_2ACF0(int a1)
{
  int v1; // ebx
  int v2; // ebx
  char v3; // al
  int v4; // [esp+0h] [ebp-88h]
  int v5; // [esp+4h] [ebp-84h]
  int v6; // [esp+8h] [ebp-80h]
  _DWORD v7[18]; // [esp+28h] [ebp-60h]
  int i; // [esp+70h] [ebp-18h]
  int j; // [esp+74h] [ebp-14h]
  int k; // [esp+78h] [ebp-10h]
  int m; // [esp+7Ch] [ebp-Ch]
  int n; // [esp+80h] [ebp-8h]
  int v13; // [esp+84h] [ebp-4h]

  qmemcpy(v7, &dword_2ABD0, sizeof(v7));
  for ( i = 0; i < 256; ++i )
  {
    dword_653F0[i] = 0;
    v6 = (unsigned __int8)(4 * *(_BYTE *)(a1 + 3 * i + 2))
       | ((unsigned __int8)(4 * *(_BYTE *)(a1 + 3 * i)) << 16)
       | ((unsigned __int8)(4 * *(_BYTE *)(a1 + 3 * i + 1)) << 8);
    v1 = (sub_2AC20(a1: v6) & 0xF0) << 12;
    v2 = (16 * (sub_2AC50(a1: v6) & 0xF0)) | v1;
    dword_657F0[i] = v2 | ((sub_2AC80(a1: v6) & 0xF0) >> 4);
  }
  for ( j = 2; j < 18; ++j )
  {
    v5 = v7[j];
    v4 = j << 8;
    for ( i = 0; i < 256; ++i )
      dword_653F0[i + v4] = v5 * dword_657F0[i];
  }
  v13 = 0;
  for ( k = 0; k < 16; ++k )
  {
    for ( m = 0; m < 16; ++m )
    {
      for ( n = 0; n < 16; ++n )
      {
        v3 = sub_2AF40(a1: 4 * m, a2: 4 * k, a3: 4 * n, a4: a1);
        byte_643F0[v13++] = v3;
      }
    }
  }
}
