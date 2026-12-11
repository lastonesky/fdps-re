// sub_30A30  @0x30A30-0x30CA2
// Hex-Rays decompilation, verbatim.
int __cdecl sub_30A30(int a1, int a2)
{
  int v2; // eax
  int i; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  _BYTE v10[60]; // [esp+10h] [ebp-60h]
  char v11[20]; // [esp+4Ch] [ebp-24h] BYREF
  unsigned __int8 *v12; // [esp+60h] [ebp-10h]
  int v13; // [esp+64h] [ebp-Ch]
  char v14; // [esp+68h] [ebp-8h]
  char v15; // [esp+6Ch] [ebp-4h]

  qmemcpy(v10, dword_30230, sizeof(v10));
  v14 = 0;
  v2 = sub_3C217();
  while ( v14 == 0 )
  {
    for ( i = sub_56588(a1: v2); ; i = getch(a1: v4) )
    {
      v4 = sub_432E0(a1: i);
      if ( v4 == 0 )
        break;
    }
    sprintf(a1: v11, a2: "%s\\Pack.vfs", byte_643E8);
    v2 = access(a1: v11, a2: 0);
    v15 = v2;
    if ( (_BYTE)v2 == 0 )
    {
      v12 = (unsigned __int8 *)sub_2A110(a1: v11, a2: aPassDat);
      v2 = *v12 - 48;
      v13 = v2;
    }
    if ( v15 != 0 && a1 >= 18 || a1 >= 18 && v13 == 1 )
    {
      sub_20580(a1: 40);
      v5 = sub_1FF30(a1: dword_643D0, a2: 547, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      getch(a1: v5);
      sub_1FF30(a1: dword_643D0, a2: 554, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
      v6 = j___delay(a1: 20000);
      v2 = sub_207F0(a1: v6);
    }
    else if ( v15 != 0 && a1 < 18 || a1 < 18 && v13 == 2 )
    {
      sub_20580(a1: 40);
      v7 = sub_1FF30(a1: dword_643D0, a2: 546, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      getch(a1: v7);
      sub_1FF30(a1: dword_643D0, a2: 554, a3: 703498, a4: 320, a5: 208, a6: 0, a7: 109);
      v8 = j___delay(a1: 20000);
      v2 = sub_207F0(a1: v8);
    }
    else
    {
      v14 = 1;
    }
  }
  sub_56560(a1: v2);
  if ( byte_60008 != 0 )
  {
    dword_69D54 = (unsigned __int8)v10[2 * a1 + a2];
    return sub_3C5CB(a1: dword_69D54 + 1);
  }
  else
  {
    dword_69D54 = -1;
    return sub_3C217();
  }
}
