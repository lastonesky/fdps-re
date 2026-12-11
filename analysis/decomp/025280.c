// sub_25280  @0x25280-0x25986
// Hex-Rays decompilation, verbatim.
int __cdecl sub_25280(int a1)
{
  int v1; // eax
  int v3; // [esp+8h] [ebp-D8h]
  int v4; // [esp+20h] [ebp-C0h]
  int v5; // [esp+38h] [ebp-A8h]
  unsigned __int8 v6[52]; // [esp+48h] [ebp-98h] BYREF
  _DWORD v7[4]; // [esp+7Ch] [ebp-64h] BYREF
  int v8; // [esp+8Ch] [ebp-54h] BYREF
  int v9; // [esp+90h] [ebp-50h]
  int v10; // [esp+94h] [ebp-4Ch]
  int v11; // [esp+98h] [ebp-48h]
  int v12; // [esp+9Ch] [ebp-44h]
  int v13; // [esp+A0h] [ebp-40h]
  int v14; // [esp+A4h] [ebp-3Ch]
  int v15; // [esp+A8h] [ebp-38h]
  int v16; // [esp+ACh] [ebp-34h]
  int v17; // [esp+B0h] [ebp-30h]
  int v18; // [esp+B4h] [ebp-2Ch]
  int v19; // [esp+B8h] [ebp-28h]
  int v20; // [esp+BCh] [ebp-24h]
  unsigned __int8 *v21; // [esp+C0h] [ebp-20h]
  int v22; // [esp+C4h] [ebp-1Ch]
  int v23; // [esp+C8h] [ebp-18h]
  _BYTE *v24; // [esp+CCh] [ebp-14h]
  int v26; // [esp+D4h] [ebp-Ch] BYREF
  int v27; // [esp+D8h] [ebp-8h]
  _BOOL1 v28; // [esp+DCh] [ebp-4h]

  v7[0] = 7;
  v7[1] = dword_24D20[1];
  v7[2] = dword_24D20[2];
  v7[3] = dword_24D20[3];
  v8 = 0;
  v9 = dword_24D30[1];
  v10 = dword_24D30[2];
  v11 = dword_24D30[3];
  v27 = -1;
  while ( 1 )
  {
LABEL_2:
    if ( sub_25210(a1) == 0 )
      return v27;
    v23 = sub_11E50(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: 0, a4: 1, a5: 1, a6: 3);
    sub_10B20();
    if ( v23 == 0 )
      v9 = 1;
    v26 = sub_160D0(a1: (int)&v8);
    sub_16120(a1: (int)v7, a2: (int)&v8, a3: v26);
    v12 = sub_161F0(a1: (int)v7, a2: (int)v7, a3: &v8, a4: &v26);
    sub_161A0(a1: (int)v7, a2: (int)&v8, a3: v26);
    sub_2BC40();
    v13 = dword_69CD4;
    v14 = dword_69CCC;
    if ( v12 == -1 )
      return v27;
    switch ( v26 )
    {
      case 0:
        while ( 1 )
        {
          v12 = sub_25990(a1, a2: 1, a3: &v26);
          if ( v12 != -1 )
          {
            v5 = v26;
            v12 = *(unsigned __int8 *)(sub_2CFA0(a1) + 2 * v5 + 11);
            v24 = (_BYTE *)sub_18B30(a1: v12);
            dword_69CD0 = (unsigned __int8)v24[18] + 2;
            v28 = v24[13] == 28;
            v16 = (unsigned __int8)v24[16];
            v15 = sub_11E50(
                    a1: dword_69CD4 / 24,
                    a2: dword_69CCC / 24,
                    a3: (int)v6,
                    a4: v16,
                    a5: v28,
                    a6: (unsigned __int8)v24[21]);
            v12 = sub_2B280(a1: (unsigned __int8)v24[21], a2: v15, a3: v6);
            sub_10B20();
            dword_69CD0 = 1;
            if ( v16 <= 15 )
              v15 = sub_11E50(
                      a1: dword_69CD4 / 24,
                      a2: dword_69CCC / 24,
                      a3: (int)v6,
                      a4: (unsigned __int8)v24[18],
                      a5: 0,
                      a6: (unsigned __int8)v24[21]);
            else
              v15 = sub_13670(
                      a1: dword_69CD4 / 24,
                      a2: dword_69CCC / 24,
                      a3: (int)v6,
                      a4: v13 / 24,
                      a5: v14 / 24,
                      a6: v16 - 16,
                      a7: 1);
            sub_10B20();
            if ( v24[13] == 28 || v24[13] == 25 )
            {
              v22 = sub_2CFA0(a1);
              if ( v12 != -1 )
                v12 = sub_2B280(a1: 6, a2: v6[0], a3: nullptr);
              if ( v12 != -1 )
              {
                dword_6437C = dword_69CD4 / 24;
                dword_64380 = dword_69CCC / 24;
                dword_69CD0 = 0;
                sub_2D7E0(a1);
                dword_69CD0 = 1;
              }
            }
            if ( v12 != -1 )
            {
              sub_26270(a1, a2: v26, a3: v15, a4: v6);
              sub_119B0(a1);
              return 1;
            }
            dword_69CD0 = 0;
            sub_2D7E0(a1);
            dword_69CD0 = 1;
            v12 = 1;
          }
          if ( v12 != 1 )
            goto LABEL_2;
        }
      case 1:
        v26 = 0;
        v12 = sub_25990(a1, a2: 0, a3: &v26);
        if ( v12 != -1 )
        {
          v21 = (unsigned __int8 *)malloc(a1: 100);
          v23 = sub_11E50(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: (int)v21, a4: 1, a5: 1, a6: 3);
          dword_69CD0 = 1;
          v12 = sub_2B280(a1: 3, a2: v23, a3: v21);
          v18 = sub_2D830();
          sub_10B20();
          sub_2D550(a1: v13, a2: v14);
          v1 = free(a1: v21);
          sub_56523(a1: v1);
          if ( v12 != -1 )
          {
            v4 = v26;
            v17 = *(unsigned __int8 *)(2 * v4 + sub_2CFA0(a1) + 11);
            if ( sub_25CF0(a1: v18, a2: v17) == -1 )
            {
              v19 = v26;
              v26 = 0;
              v12 = sub_25990(a1: v18, a2: 0, a3: &v26);
              if ( v12 != -1 )
              {
                v3 = v26;
                v20 = *(unsigned __int8 *)(2 * v3 + sub_2CFA0(a1: v18) + 11);
                sub_25C90(a1: v18, a2: v26);
                sub_25CF0(a1: v18, a2: v17);
                sub_25C90(a1, a2: v19);
                sub_25CF0(a1, a2: v20);
                sub_24D40(a1: v18);
                sub_24D40(a1);
                v27 = 2;
              }
            }
            else
            {
              sub_25C90(a1, a2: v26);
              sub_24D40(a1);
              v27 = 2;
            }
          }
        }
        break;
      case 2:
        sub_25D70(a1);
        break;
      default:
        v26 = 0;
        v12 = sub_25990(a1, a2: 0, a3: &v26);
        if ( v12 != -1 )
          sub_25C90(a1, a2: v26);
        sub_24D40(a1);
        break;
    }
  }
}
