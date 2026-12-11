// sub_27BF0  @0x27BF0-0x280FD
// Hex-Rays decompilation, verbatim.
int __cdecl sub_27BF0(int a1)
{
  _BYTE v2[100]; // [esp+0h] [ebp-12Ch] BYREF
  unsigned __int8 v3[100]; // [esp+64h] [ebp-C8h] BYREF
  _BYTE v4[40]; // [esp+C8h] [ebp-64h] BYREF
  int v5; // [esp+F0h] [ebp-3Ch]
  int v6; // [esp+F4h] [ebp-38h] BYREF
  int v7; // [esp+F8h] [ebp-34h] BYREF
  int i; // [esp+FCh] [ebp-30h]
  int v9; // [esp+100h] [ebp-2Ch]
  int v10; // [esp+104h] [ebp-28h]
  int v11; // [esp+108h] [ebp-24h]
  unsigned __int8 *v12; // [esp+10Ch] [ebp-20h]
  int v13; // [esp+110h] [ebp-1Ch]
  int v14; // [esp+114h] [ebp-18h]
  unsigned __int8 *v15; // [esp+118h] [ebp-14h]
  unsigned __int8 *v16; // [esp+11Ch] [ebp-10h]
  int v17; // [esp+120h] [ebp-Ch]
  int v18; // [esp+124h] [ebp-8h]

  v6 = 0;
  v7 = 0;
  do
  {
    v10 = sub_16830();
    v13 = malloc(a1: 64000);
    memmove(a1: v13, a2: 655360, a3: 64000);
    v11 = malloc(a1: 22499);
    sub_2F080(a1: v10 + 15192, a2: 320, a3: v11, a4: 151, a5: 151, a6: 149);
    sub_162F0(a1, a2: v10);
    sub_276C0(a1, a2: v6, a3: v7, a4: v10 + 15192, a5: 320);
    v12 = (unsigned __int8 *)sub_2CFA0(a1);
    v14 = v12[2];
    for ( i = 0; i < 9; ++i )
      sub_16E70(a1: v13, a2: v10, a3: i);
    v5 = sub_28100(a1, a2: v10, a3: v11, a4: &v6, a5: &v7);
    sub_168D0(a1: v10, a2: v13);
    free(a1: v10);
    free(a1: v11);
    free(a1: v13);
    if ( v5 == -1 )
      return -1;
    sub_27810(a1, a2: (int)v4);
    v16 = (unsigned __int8 *)sub_18BC0(a1: (unsigned __int8)v4[v7]);
    dword_69CD0 = v16[4] + 2;
    v17 = v16[3];
    if ( v17 != 0 )
    {
      v18 = sub_11E50(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: (int)v3, a4: v17, a5: 0, a6: v16[6]);
      v5 = sub_2B280(a1: v16[6], a2: v18, a3: v3);
      sub_10B20();
      if ( v17 <= 15 )
      {
        v18 = sub_11E50(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: (int)v3, a4: v16[4], a5: 0, a6: v16[6]);
      }
      else
      {
        v15 = (unsigned __int8 *)sub_2CFA0(a1);
        v18 = sub_13670(
                a1: dword_69CD4 / 24,
                a2: dword_69CCC / 24,
                a3: (int)v3,
                a4: *v15,
                a5: v15[1],
                a6: v17 - 16,
                a7: 1);
        sub_2A1C0(a1: aChessWav_1);
      }
    }
    else
    {
      v17 = dword_69CD0 - 2;
      dword_69CD0 = 1;
      v18 = sub_11E50(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: (int)v3, a4: v17, a5: 0, a6: 0);
      v5 = 4;
      if ( v18 == 0 )
        v5 = 5;
      v5 = sub_2B280(a1: v5, a2: 0, a3: v3);
    }
    if ( v5 == 1 && v4[v7] == 21 )
    {
      sub_10B20();
      if ( v3[0] == a1 )
        v5 = -1;
      if ( v5 == 1 )
        v5 = sub_2B280(a1: 6, a2: v3[0], a3: nullptr);
      if ( v5 == 1 )
      {
        dword_6437C = dword_69CD4 / 24;
        dword_64380 = dword_69CCC / 24;
        dword_69CD0 = 0;
        sub_2D7E0(a1);
        dword_69CD0 = 1;
      }
    }
    sub_10B20();
    if ( v5 == 1 )
    {
      sub_1A4A0(a1, a2: (unsigned __int8)v4[v7], a3: v18, a4: v3);
      v9 = sub_26150(a1: (int)v2);
      sub_1D690();
      sub_1D960(a1, a2: v9, a3: (int)v2);
      i = v12[33];
      if ( v12[7] > 8u )
        i += 30;
      dword_69CEC /= i;
      sub_1DD00(a1);
    }
    dword_69CD0 = 1;
    sub_2D7E0(a1);
  }
  while ( v5 != 1 );
  return 1;
}
