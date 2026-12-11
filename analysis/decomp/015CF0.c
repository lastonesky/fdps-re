// sub_15CF0  @0x15CF0-0x160CD
// Hex-Rays decompilation, verbatim.
int __cdecl sub_15CF0(int a1, int a2, _DWORD *a3, int a4)
{
  int v4; // eax
  int v5; // eax
  int i; // [esp+8h] [ebp-64h]
  int v8; // [esp+Ch] [ebp-60h]
  _BYTE v9[32]; // [esp+10h] [ebp-5Ch] BYREF
  int v10; // [esp+30h] [ebp-3Ch]
  int v11; // [esp+34h] [ebp-38h]
  int v12; // [esp+38h] [ebp-34h]
  int v13; // [esp+3Ch] [ebp-30h]
  unsigned __int8 *v14; // [esp+40h] [ebp-2Ch]
  int v15; // [esp+44h] [ebp-28h]
  signed int v16; // [esp+48h] [ebp-24h]
  int v17; // [esp+4Ch] [ebp-20h]
  int v18; // [esp+50h] [ebp-1Ch]
  int v19; // [esp+54h] [ebp-18h]
  int v20; // [esp+58h] [ebp-14h]
  int v21; // [esp+5Ch] [ebp-10h] BYREF
  int v22; // [esp+60h] [ebp-Ch]
  int v23; // [esp+64h] [ebp-8h]

  v23 = -1;
  while ( 1 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
        *a3 = 0;
        dword_69CEC = 0;
        v11 = sub_25110(a1, a2: 0);
        if ( v11 == -1 )
        {
          *a3 = 1;
        }
        else
        {
          v12 = sub_251D0(a1, a2: v11);
          v13 = sub_18B30(a1: v12);
          v16 = *(unsigned __int8 *)(v13 + 11);
          v17 = *(unsigned __int8 *)(v13 + 12);
          if ( sub_11E50(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: 0, a4: v17, a5: v16, a6: 0) == 0 )
            *a3 = 1;
          sub_10B20();
        }
        if ( sub_25210(a1) == 0 )
          a3[2] = 1;
        if ( sub_27810(a1, a2: 0) == 0 )
          a3[1] = 1;
        v15 = sub_2CFA0(a1);
        if ( *(_BYTE *)(v15 + 39) != 0 )
          a3[1] = 1;
        for ( i = 0; ; ++i )
        {
          if ( i >= 4 )
          {
            v8 = -1;
            goto LABEL_19;
          }
          if ( a3[i] == 0 )
            break;
        }
        v8 = i;
LABEL_19:
        v21 = v8;
        sub_16120(a1: a2, a2: a3, a3: v8);
        v10 = sub_161F0(a1: a2, a2: a3, a3: &v21);
        sub_161A0(a1: a2, a2: a3, a3: v21);
        sub_2BC40();
        if ( v10 == -1 )
          return v23;
        if ( v21 != 0 )
          break;
        v18 = dword_69CD4;
        v19 = dword_69CCC;
        v14 = (unsigned __int8 *)malloc(a1: 100);
        v12 = sub_11E50(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: (int)v14, a4: v17, a5: v16, a6: 0);
        dword_69CD0 = 1;
        v10 = sub_2B280(a1: 0, a2: v12, a3: v14);
        sub_10B20();
        v4 = free(a1: v14);
        sub_56523(a1: v4);
        if ( v10 != -1 )
        {
          v20 = sub_2D830();
          sub_1C2B0(a1, a2: v20);
          sub_18D50(a1, a2: v20);
          v22 = sub_26150(a1: (int)v9);
          sub_1D690(a1: v22);
          dword_69CEC = 15 * dword_69CEC / 10;
          sub_1DD00(a1);
          sub_1D960(a1, a2: v22, a3: (int)v9);
          v5 = sub_119B0(a1);
          sub_56523(a1: v5);
          return 1;
        }
        sub_2D550(a1: v18, a2: v19);
      }
      if ( v21 != 1 )
        break;
      v10 = sub_27BF0(a1);
      if ( v10 != -1 )
      {
        sub_119B0(a1);
        byte_60159 = 1;
        return 1;
      }
    }
    if ( v21 != 2 )
      break;
    v10 = sub_25280(a1);
    if ( v10 == 2 )
    {
      v23 = 1;
    }
    else if ( v10 != -1 )
    {
      dword_69CEC = 0;
      return 1;
    }
  }
  if ( a4 == 0 )
    sub_120D0(a1);
  sub_184E0(a1);
  sub_119B0(a1);
  return 1;
}
