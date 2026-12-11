// sub_10010  @0x10010-0x10755
// Hex-Rays decompilation, verbatim.
int __cdecl sub_10010(int a1, int a2)
{
  int result; // eax
  unsigned __int8 *v3; // [esp+28h] [ebp-24h]
  unsigned __int8 *v4; // [esp+28h] [ebp-24h]
  int v5; // [esp+28h] [ebp-24h]
  unsigned __int8 *v6; // [esp+28h] [ebp-24h]
  unsigned __int8 *v7; // [esp+28h] [ebp-24h]
  unsigned __int8 *v8; // [esp+28h] [ebp-24h]
  int v9; // [esp+2Ch] [ebp-20h]
  int v10; // [esp+30h] [ebp-1Ch] BYREF
  unsigned int v11; // [esp+34h] [ebp-18h]
  int v12; // [esp+38h] [ebp-14h]
  int v13; // [esp+3Ch] [ebp-10h]
  int v14; // [esp+40h] [ebp-Ch]
  _BYTE v15[4]; // [esp+44h] [ebp-8h] BYREF
  unsigned __int8 v16; // [esp+48h] [ebp-4h] BYREF
  unsigned __int8 v17; // [esp+49h] [ebp-3h]

  v3 = (unsigned __int8 *)sub_2CFA0(a1);
  result = *(_BYTE *)(sub_2CFA0(a1) + 5) & 1;
  if ( result == 0 )
  {
    v12 = v3[52] & 0xF;
    v11 = v3[53];
    v13 = v3[54];
    result = v3[61];
    v9 = result;
    switch ( v12 )
    {
      case 0:
        if ( sub_12C10(a1, a2) == 0 && sub_126B0(a1, a2) == 0 && sub_127C0(a1, a2) == 0 )
          sub_120D0(a1);
        goto LABEL_93;
      case 1:
        if ( sub_12C10(a1, a2) == 0 && sub_126B0(a1, a2) == 0 )
          sub_120D0(a1);
        goto LABEL_93;
      case 2:
        if ( sub_12C10(a1, a2) == 0 && sub_12230(a1, a2) == 0 )
          sub_120D0(a1);
        goto LABEL_93;
      case 3:
        if ( sub_12C10(a1, a2) == 0 )
        {
          v14 = sub_2D9B0(a1: v11, a2: &v10);
          if ( v14 == -1 )
          {
            if ( sub_126B0(a1, a2) == 0 && sub_127C0(a1, a2) == 0 )
              sub_120D0(a1);
          }
          else
          {
            v4 = (unsigned __int8 *)sub_2CFA0(a1: v14);
            sub_2D7E0(a1);
            if ( sub_119E0(a1: *v4, a2: v4[1], a3: a1, a4: a2) == 0 )
              sub_120D0(a1);
            dword_69CD0 = 0;
          }
        }
        goto LABEL_93;
      case 4:
        dword_69CD0 = 0;
        sub_2D7E0(a1);
        if ( sub_119E0(a1: v11, a2: v13, a3: a1, a4: a2) == 0 )
          sub_120D0(a1);
        goto LABEL_93;
      case 5:
        if ( sub_12C10(a1, a2) == 0 )
        {
          dword_69CD0 = 0;
          sub_2D7E0(a1);
          if ( byte_640D8[v9] != 0 || sub_13E10(a1: v9, a2: &v16) != 0 )
          {
            if ( sub_126B0(a1, a2) == 0 && sub_127C0(a1, a2) == 0 )
              sub_120D0(a1);
          }
          else
          {
            if ( sub_119E0(a1: v16, a2: v17, a3: a1, a4: a2) == 0 )
              sub_120D0(a1);
            v5 = sub_2CFA0(a1);
            if ( *(_BYTE *)v5 == v16 && *(_BYTE *)(v5 + 1) == v17 )
            {
              v11 = *(unsigned __int8 *)(3 * v9 + dword_6013C + 83);
              v13 = *(__int16 *)(dword_6013C + 3 * v9 + 84);
              if ( v11 < 2 )
              {
                *(_BYTE *)(v5 + 49) = v11;
                *(_WORD *)(v5 + 50) = v13;
                if ( v11 == 0 )
                  sub_25CF0(a1, a2: v13);
              }
              byte_640D8[v9] = 1;
              sub_2E6A0();
              *(_BYTE *)(v5 + 52) = 7;
              sub_2A1C0(a1: aChessWav);
            }
          }
        }
        goto LABEL_93;
      case 7:
        dword_69CD0 = 0;
        sub_2D7E0(a1);
        if ( sub_119E0(a1: v11, a2: v13, a3: a1, a4: a2) == 0 )
          sub_120D0(a1);
        v6 = (unsigned __int8 *)sub_2CFA0(a1);
        if ( *v6 == v11 && v6[1] == v13 )
        {
          v15[0] = a1;
          if ( v6[7] >= 0x24u && v6[7] <= 0x27u )
            sub_26DD0(a1: 1, a2: (int)v15, a3: aPosionSaf);
          *(_BYTE *)(sub_2CFA0(a1) + 5) = 1;
        }
        goto LABEL_93;
      case 8:
        return result;
      case 9:
        v14 = sub_2D9B0(a1: v11, a2: &v10);
        if ( v14 == -1 )
        {
          if ( sub_12C10(a1, a2) == 0 && sub_126B0(a1, a2) == 0 && sub_127C0(a1, a2) == 0 )
            sub_120D0(a1);
        }
        else
        {
          v7 = (unsigned __int8 *)sub_2CFA0(a1: v14);
          sub_2D7E0(a1);
          if ( sub_119E0(a1: *v7, a2: v7[1], a3: a1, a4: a2) == 0
            && sub_12C10(a1, a2) == 0
            && sub_126B0(a1, a2) == 0
            && sub_127C0(a1, a2) == 0 )
          {
            sub_120D0(a1);
          }
        }
        goto LABEL_93;
      case 10:
        sub_13040(a1, a2);
        if ( dword_63F8C >= 6 )
          sub_27150(a1, a2);
        sub_12230(a1, a2);
        if ( dword_63F78 < 6 )
        {
          if ( sub_126B0(a1, a2) == 0 )
            sub_120D0(a1);
          goto LABEL_93;
        }
        break;
      case 11:
        if ( v3[7] >= 0x3Cu && v3[7] <= 0x3Eu )
          sub_10760();
        sub_13420(a1, a2);
        if ( dword_63F88 >= 6 )
          sub_13C90(a1, a2);
        sub_12230(a1, a2);
        if ( dword_63F78 < 6 )
        {
          if ( sub_126B0(a1, a2) == 0 )
            sub_120D0(a1);
          goto LABEL_93;
        }
        break;
      default:
LABEL_93:
        v8 = (unsigned __int8 *)sub_2CFA0(a1);
        sub_2DDC0(a1: *v8, a2: v8[1], a3: 1);
        *(_BYTE *)(80 * a1 + dword_69CD8 + 5) |= 0x80u;
        return sub_2BC40();
    }
    sub_12E50(a1, a2);
    goto LABEL_93;
  }
  return result;
}
