// sub_10DE0  @0x10DE0-0x1145B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_10DE0(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int i; // [esp+0h] [ebp-50h]
  int v6; // [esp+4h] [ebp-4Ch]
  int v7; // [esp+8h] [ebp-48h]
  int v8; // [esp+Ch] [ebp-44h]
  int v9; // [esp+Ch] [ebp-44h]
  int v10; // [esp+Ch] [ebp-44h]
  int v11; // [esp+Ch] [ebp-44h]
  unsigned __int8 *v12; // [esp+14h] [ebp-3Ch]
  int v13; // [esp+18h] [ebp-38h]
  int v14; // [esp+28h] [ebp-28h]
  int v15; // [esp+2Ch] [ebp-24h]
  int v16; // [esp+34h] [ebp-1Ch]
  _BYTE v17[4]; // [esp+3Ch] [ebp-14h]
  int v18; // [esp+40h] [ebp-10h]
  int v19; // [esp+44h] [ebp-Ch]
  int v20; // [esp+48h] [ebp-8h]
  unsigned __int8 v21; // [esp+4Ch] [ebp-4h]

  v21 = 0;
  v14 = *(__int16 *)dword_60144;
  v15 = *(__int16 *)(dword_60144 + 2);
  v16 = 2 * v14;
  v13 = dword_60144 + 4;
  *(_BYTE *)(dword_60144 + 4 + 2 * a2 + 2 * v14 * a3 + 1) = 0;
  byte_63C50[400 * v21] = a2;
  byte_63930[400 * v21] = a3;
  *(_WORD *)&v17[2 * v21] = 1;
  while ( 1 )
  {
    result = 2 * v21;
    if ( *(_WORD *)&v17[result] == 0 )
      break;
    v6 = v21;
    v7 = v21 ^ 1;
    *(_WORD *)&v17[2 * v7] = 0;
    for ( i = 0; *(__int16 *)&v17[2 * v6] > i; ++i )
    {
      v12 = (unsigned __int8 *)(v16 * (unsigned __int8)byte_63930[400 * v6 + i]
                              + 2 * (unsigned __int8)byte_63C50[400 * v6 + i]
                              + v13);
      v18 = v12[1];
      if ( byte_63930[400 * v6 + i] != 0 )
      {
        v19 = v12[-2 * v14];
        v20 = v12[-v16 + 1];
        sub_2B790(a1: (unsigned __int8)byte_63C50[400 * v6 + i], a2: (unsigned __int8)byte_63930[400 * v6 + i] - 1);
        v8 = *(unsigned __int8 *)(a1 + (unsigned __int8)byte_69D09) + v18;
        if ( v8 <= a4 && (v19 & 0x40) == 0 && v8 < v20 )
        {
          if ( (v19 & 0x80) != 0 )
            LOBYTE(v8) = a4;
          v12[-v16 + 1] = v8;
          byte_63C50[400 * v7 + *(__int16 *)&v17[2 * v7]] = byte_63C50[400 * v6 + i];
          byte_63930[400 * v7 + (__int16)(*(_WORD *)&v17[2 * v7])++] = byte_63930[400 * v6 + i] - 1;
        }
      }
      if ( (unsigned __int8)byte_63C50[400 * v6 + i] < v14 - 1 )
      {
        v19 = v12[2];
        v20 = v12[3];
        sub_2B790(a1: (unsigned __int8)byte_63C50[400 * v6 + i] + 1, a2: (unsigned __int8)byte_63930[400 * v6 + i]);
        v9 = *(unsigned __int8 *)(a1 + (unsigned __int8)byte_69D09) + v18;
        if ( v9 <= a4 && (v19 & 0x40) == 0 && v9 < v20 )
        {
          if ( (v19 & 0x80) != 0 )
            LOBYTE(v9) = a4;
          v12[3] = v9;
          byte_63C50[400 * v7 + *(__int16 *)&v17[2 * v7]] = byte_63C50[400 * v6 + i] + 1;
          byte_63930[400 * v7 + (__int16)(*(_WORD *)&v17[2 * v7])++] = byte_63930[400 * v6 + i];
        }
      }
      if ( (unsigned __int8)byte_63930[400 * v6 + i] < v15 - 1 )
      {
        v19 = v12[v16];
        v20 = v12[v16 + 1];
        sub_2B790(a1: (unsigned __int8)byte_63C50[400 * v6 + i], a2: (unsigned __int8)byte_63930[400 * v6 + i] + 1);
        v10 = *(unsigned __int8 *)(a1 + (unsigned __int8)byte_69D09) + v18;
        if ( v10 <= a4 && (v19 & 0x40) == 0 && v10 < v20 )
        {
          if ( (v19 & 0x80) != 0 )
            LOBYTE(v10) = a4;
          v12[v16 + 1] = v10;
          byte_63C50[400 * v7 + *(__int16 *)&v17[2 * v7]] = byte_63C50[400 * v6 + i];
          byte_63930[400 * v7 + (__int16)(*(_WORD *)&v17[2 * v7])++] = byte_63930[400 * v6 + i] + 1;
        }
      }
      if ( byte_63C50[400 * v6 + i] != 0 )
      {
        v19 = *(v12 - 2);
        v20 = *(v12 - 1);
        sub_2B790(a1: (unsigned __int8)byte_63C50[400 * v6 + i] - 1, a2: (unsigned __int8)byte_63930[400 * v6 + i]);
        v11 = *(unsigned __int8 *)(a1 + (unsigned __int8)byte_69D09) + v18;
        if ( v11 <= a4 && (v19 & 0x40) == 0 && v11 < v20 )
        {
          if ( (v19 & 0x80) != 0 )
            LOBYTE(v11) = a4;
          *(v12 - 1) = v11;
          byte_63C50[400 * v7 + *(__int16 *)&v17[2 * v7]] = byte_63C50[400 * v6 + i] - 1;
          byte_63930[400 * v7 + (__int16)(*(_WORD *)&v17[2 * v7])++] = byte_63930[400 * v6 + i];
        }
      }
    }
    v21 = v7;
  }
  return result;
}
