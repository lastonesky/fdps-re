// sub_26270  @0x26270-0x26DCB
// Hex-Rays decompilation, verbatim.
int __cdecl sub_26270(int a1, int a2, int a3, unsigned __int8 *a4)
{
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int v15; // eax
  int v16; // eax
  _BYTE v18[100]; // [esp+18h] [ebp-A0h] BYREF
  int v19; // [esp+7Ch] [ebp-3Ch]
  int v20; // [esp+80h] [ebp-38h]
  int v21; // [esp+84h] [ebp-34h]
  int v22; // [esp+88h] [ebp-30h]
  int i; // [esp+8Ch] [ebp-2Ch]
  int v24; // [esp+90h] [ebp-28h]
  int v25; // [esp+94h] [ebp-24h]
  int v26; // [esp+98h] [ebp-20h]
  int v27; // [esp+9Ch] [ebp-1Ch]
  int v28; // [esp+A0h] [ebp-18h]
  int v29; // [esp+A4h] [ebp-14h]
  int v30; // [esp+A8h] [ebp-10h]
  int v31; // [esp+ACh] [ebp-Ch]
  int v32; // [esp+B0h] [ebp-8h]
  char v33; // [esp+B4h] [ebp-4h]

  dword_64378 = 0;
  v19 = *(unsigned __int8 *)(sub_2CFA0(a1) + 2 * a2 + 11);
  v24 = sub_18B30(a1: v19);
  v20 = *(__int16 *)(v24 + 14);
  v33 = *(_BYTE *)(v24 + 13);
  switch ( v33 )
  {
    case 1:
    case 7:
      sub_26DD0(a1: a3, a2: a4, a3: aEmg00Saf);
      sub_26200(a1: a3, a2: a4, a3: v20);
      if ( v33 == 1 )
        sub_25C90(a1, a2);
      break;
    case 2:
    case 8:
      sub_26DD0(a1: a3, a2: a4, a3: aEmg05Saf);
      sub_26200(a1: a3, a2: a4, a3: v20);
      if ( v33 == 2 )
        sub_25C90(a1, a2);
      break;
    case 3:
    case 9:
      sub_26DD0(a1: a3, a2: a4, a3: aEmg08Saf);
      sub_26200(a1: a3, a2: a4, a3: v20);
      if ( v33 == 3 )
        sub_25C90(a1, a2);
      break;
    case 4:
    case 10:
      v28 = sub_2A110(a1: aMiscVfs, a2: aEarquWav);
      sub_30790(a1: v28, a2: 1, a3: -1, a4: -1);
      v30 = dword_69CE4;
      v25 = dword_69CE0;
      for ( i = 0; i < 25; ++i )
      {
        v4 = ((int (*)(void))rand)();
        v32 = v4 % 4 - 2;
        v31 = rand(a1: v4 / 4) % 4 - 2;
        dword_69CE4 = v32 + v30;
        dword_69CE0 = v31 + v25;
        sub_2BC40(a1: v31 + v25);
      }
      dword_69CE4 = v30;
      dword_69CE0 = v25;
      sub_26200(a1: a3, a2: a4, a3: v20);
      if ( v33 == 4 )
        sub_25C90(a1, a2);
      break;
    case 20:
      sub_26DD0(a1: a3, a2: a4, a3: aCureSaf);
      v26 = sub_2CFA0(a1: *a4);
      ++*(_BYTE *)(v26 + 59);
      sub_1F4E0(a1: 1, a2: 13, a3: *a4);
      v5 = sub_25C90(a1, a2);
      sub_1F310(a1: v5);
      break;
    case 15:
      sub_26DD0(a1: a3, a2: a4, a3: aCureSaf);
      v26 = sub_2CFA0(a1: *a4);
      *(_WORD *)(v26 + 66) += 15;
      sub_1F4E0(a1: 15, a2: 13, a3: *a4);
      v6 = sub_25C90(a1, a2);
      sub_1F310(a1: v6);
      break;
    case 16:
      sub_26DD0(a1: a3, a2: a4, a3: aCureSaf);
      v26 = sub_2CFA0(a1: *a4);
      *(_WORD *)(v26 + 70) += 15;
      sub_1F4E0(a1: 15, a2: 13, a3: *a4);
      v7 = sub_25C90(a1, a2);
      sub_1F310(a1: v7);
      break;
    case 17:
      sub_26DD0(a1: a3, a2: a4, a3: aCureSaf);
      v26 = sub_2CFA0(a1: *a4);
      *(_WORD *)(v26 + 55) += 7;
      sub_1F4E0(a1: 7, a2: 13, a3: *a4);
      sub_25C90(a1, a2);
      v8 = sub_24D40(a1: *a4);
      sub_1F310(a1: v8);
      break;
    case 18:
      sub_26DD0(a1: a3, a2: a4, a3: aCureSaf);
      v26 = sub_2CFA0(a1: *a4);
      *(_WORD *)(v26 + 57) += 7;
      sub_1F4E0(a1: 7, a2: 13, a3: *a4);
      sub_25C90(a1, a2);
      v9 = sub_24D40(a1: *a4);
      sub_1F310(a1: v9);
      break;
    case 19:
      sub_26DD0(a1: a3, a2: a4, a3: aCureSaf);
      v26 = sub_2CFA0(a1: *a4);
      *(_WORD *)(v26 + 62) += 7;
      sub_1F4E0(a1: 7, a2: 13, a3: *a4);
      sub_25C90(a1, a2);
      v10 = sub_24D40(a1: *a4);
      sub_1F310(a1: v10);
      break;
    case 11:
    case 32:
      sub_26FA0(a1: a3, a2: a4, a3: v20);
      if ( v33 == 11 )
        sub_25C90(a1, a2);
      break;
    case 22:
      v27 = sub_2CFA0(a1: *a4);
      if ( *(_BYTE *)(v27 + 37) != 0 )
        sub_1F7A0(a1: *a4);
      *(_BYTE *)(v27 + 37) = 0;
      sub_26DD0(a1: a3, a2: a4, a3: aCureSaf);
      sub_1F8E0(a1: a3, a2: a4, a3: 255);
      v11 = sub_25C90(a1, a2);
      sub_1F310(a1: v11);
      break;
    case 24:
      v27 = sub_2CFA0(a1: *a4);
      if ( *(_BYTE *)(v27 + 38) != 0 )
        sub_1F7A0(a1: *a4);
      *(_BYTE *)(v27 + 38) = 0;
      sub_26DD0(a1: a3, a2: a4, a3: aCureSaf);
      sub_1F8E0(a1: a3, a2: a4, a3: 255);
      v12 = sub_25C90(a1, a2);
      sub_1F310(a1: v12);
      break;
    case 12:
      sub_26DD0(a1: a3, a2: a4, a3: aCurempSaf);
      sub_1F8E0(a1: a3, a2: a4, a3: 255);
      for ( i = 0; i < a3; ++i )
      {
        v26 = sub_2CFA0(a1: a4[i]);
        if ( *(_WORD *)(v26 + 70) != 0 )
        {
          v21 = sub_27570(a1: a4[i], a2: v20);
          sub_1F4E0(a1: v21, a2: 13, a3: a4[i]);
        }
        else
        {
          sub_1F660(a1: a4[i]);
        }
      }
      v13 = sub_25C90(a1, a2);
      sub_1F310(a1: v13);
      break;
    default:
      break;
  }
  if ( v33 == 30 )
  {
    for ( i = 0; i < a3; ++i )
    {
      v26 = sub_2CFA0(a1: a4[i]);
      v21 = sub_28430(a1: a4[i], a2: v20);
      sub_1F4E0(a1: v21, a2: 0, a3: a4[i]);
    }
    sub_1F310(a1: i);
  }
  if ( v33 == 33 )
  {
    v29 = sub_2CFA0(a1: *a4);
    sub_20580(a1: *(unsigned __int8 *)(v29 + 7));
    if ( *(_BYTE *)(v29 + 7) == 9 )
    {
      sub_1FF30(a1: dword_643D0, a2: 542, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      *(_WORD *)(v29 + 55) += 30;
      *(_WORD *)(v29 + 57) += 30;
      ++*(_BYTE *)(v29 + 59);
      sub_28280(a1: *a4, a2: 29);
      sub_25C90(a1, a2);
      v14 = sub_24D40(a1: *a4);
    }
    else
    {
      v14 = sub_1FF30(a1: dword_643D0, a2: 541, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    }
    sub_207F0(a1: v14);
  }
  if ( v33 == 34 )
  {
    v29 = sub_2CFA0(a1: *a4);
    sub_20580(a1: *(unsigned __int8 *)(v29 + 7));
    if ( *(_BYTE *)(v29 + 7) == 9 )
    {
      sub_1FF30(a1: dword_643D0, a2: 543, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      *(_WORD *)(v29 + 66) += 100;
      v15 = sub_25C90(a1, a2);
    }
    else
    {
      v15 = sub_1FF30(a1: dword_643D0, a2: 541, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    }
    sub_207F0(a1: v15);
  }
  if ( v33 == 35 )
  {
    v29 = sub_2CFA0(a1: *a4);
    sub_20580(a1: *(unsigned __int8 *)(v29 + 8));
    if ( *(_BYTE *)(v29 + 8) == 8 )
    {
      if ( sub_34290(a1: *a4, a2: 163) == -1 )
      {
        v16 = sub_1FF30(a1: dword_643D0, a2: 544, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      }
      else
      {
        sub_1FF30(a1: dword_643D0, a2: 545, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
        sub_25C90(a1: *a4, a2);
        i = sub_34290(a1: *a4, a2: 163);
        sub_25C90(a1: *a4, a2: i);
        v16 = sub_25CF0(a1: *a4, a2: 190);
      }
    }
    else
    {
      v16 = sub_1FF30(a1: dword_643D0, a2: 541, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    }
    sub_207F0(a1: v16);
  }
  dword_69CEC = 0;
  v22 = sub_26150(a1: v18);
  sub_1D690();
  return sub_1D960(a1, a2: v22, a3: v18);
}
