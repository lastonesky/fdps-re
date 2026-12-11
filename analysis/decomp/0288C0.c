// sub_288C0  @0x288C0-0x28EAD
// Hex-Rays decompilation, verbatim.
int __cdecl sub_288C0(int a1, int a2, int a3, unsigned __int8 *a4)
{
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int result; // eax
  __int16 *v8; // [esp+8h] [ebp-74h]
  int v9; // [esp+10h] [ebp-6Ch]
  int v10; // [esp+2Ch] [ebp-50h]
  int v11; // [esp+30h] [ebp-4Ch]
  _DWORD v12[8]; // [esp+38h] [ebp-44h] BYREF
  int v13; // [esp+58h] [ebp-24h]
  int i; // [esp+5Ch] [ebp-20h]
  int v15; // [esp+60h] [ebp-1Ch]
  int j; // [esp+64h] [ebp-18h]
  int v17; // [esp+68h] [ebp-14h]
  int v18; // [esp+6Ch] [ebp-10h]
  int v19; // [esp+70h] [ebp-Ch]
  int v20; // [esp+74h] [ebp-8h]
  _BYTE *v21; // [esp+78h] [ebp-4h]

  v13 = 0;
  v12[5] = 3947579;
  v12[6] = dword_27638[1];
  v12[7] = dword_27638[2];
  dword_69CD0 = 0;
  sub_290D0(a1: a2);
  v11 = sub_18BC0(a1: a2);
  v10 = sub_2CFA0(a1);
  *(_WORD *)(v10 + 68) -= *(unsigned __int8 *)(v11 + 5);
  if ( a2 == 11 )
    sprintf(a1: v12, a2: "Emg%02d.saf", 10);
  else
    sprintf(a1: v12, a2: "Emg%02d.saf", a2);
  if ( a2 == 11 )
  {
    sub_285E0();
  }
  else if ( a2 == 33 )
  {
    v21 = (_BYTE *)sub_2A110(a1: aMiscVfs, a2: aEmg331Saf);
    sub_22290(a1: v21);
    free(a1: v21);
  }
  if ( a2 == 10 || a2 == 11 )
  {
    v13 = sub_2A110(a1: aMiscVfs, a2: aEarquWav_0);
    sub_30790(a1: v13, a2: 1, a3: -1, a4: -1);
    v19 = dword_69CE4;
    v4 = dword_69CE0;
    v20 = dword_69CE0;
    for ( i = 0; i < 25; ++i )
    {
      v5 = rand(a1: v4);
      v17 = v5 % 4 - 2;
      v18 = rand(a1: v5 / 4) % 4 - 2;
      dword_69CE4 = v17 + v19;
      dword_69CE0 = v18 + v20;
      sub_2BC40(a1: v18 + v20);
      v4 = i;
    }
    dword_69CE4 = v19;
    dword_69CE0 = v20;
  }
  v6 = sub_26DD0(a1: a3, a2: (int)a4, a3: (const char *)v12);
  if ( a2 >= 14 && a2 <= 16 || a2 == 33 )
  {
    for ( i = 0; ; ++i )
    {
      v6 = i;
      if ( i >= a3 )
        break;
      v9 = a4[i];
      v8 = (__int16 *)sub_18BC0(a1: a2);
      v15 = sub_27040(a1: v9, a2: *v8);
      sub_1F4E0(a1: v15, a2: 39, a3: a4[i]);
    }
  }
  else
  {
    switch ( a2 )
    {
      case 21:
        sub_2D550(a1: 24 * dword_6437C, a2: 24 * dword_64380);
        v21 = (_BYTE *)sub_2CFA0(a1: *a4);
        *v21 = dword_6437C;
        v21[1] = dword_64380;
        v6 = sub_26DD0(a1: a3, a2: (int)a4, a3: (const char *)v12);
        break;
      case 22:
        for ( i = 0; ; ++i )
        {
          v6 = i;
          if ( i >= a3 )
            break;
          v21 = (_BYTE *)sub_2CFA0(a1: a4[i]);
          v21[5] &= ~0x80u;
        }
        break;
      case 24:
        for ( i = 0; ; ++i )
        {
          v6 = i;
          if ( i >= a3 )
            break;
          v21 = (_BYTE *)sub_2CFA0(a1: a4[i]);
          if ( v21[37] != 0 || v21[38] != 0 || v21[39] != 0 )
            sub_1F7A0(a1: a4[i]);
          memset(a1: v21 + 37, a2: 0, a3: 3);
        }
        break;
      case 17:
        sub_1F8E0(a1: a3, a2: a4, a3: 43);
        sub_1F8E0(a1: a3, a2: a4, a3: 43);
        for ( i = 0; ; ++i )
        {
          v6 = i;
          if ( i >= a3 )
            break;
          if ( sub_28F40(a1: 17, a2: a4[i]) == 0 )
            sub_1F660(a1: a4[i]);
        }
        break;
      case 18:
      case 19:
        for ( i = 0; ; ++i )
        {
          v6 = i;
          if ( i >= a3 )
            break;
          if ( sub_28F40(a1: a2, a2: a4[i]) == 0 )
            sub_1F660(a1: a4[i]);
        }
        break;
      case 20:
        for ( j = 0; j < 3; ++j )
        {
          for ( i = 0; i < a3; ++i )
          {
            if ( sub_28F40(a1: j, a2: a4[i]) != 0 )
            {
              sub_1FBD0(a1: a4[i], a2: &v12[j + 5]);
              sub_24D40(a1: a4[i]);
            }
          }
          sub_1F310(a1: i);
          v6 = j;
        }
        break;
      default:
        for ( i = 0; ; ++i )
        {
          v6 = i;
          if ( i >= a3 )
            break;
          v15 = sub_282F0(a1, a2: a4[i], a3: a2);
          if ( v15 != 0 )
          {
            sub_1F4E0(a1: v15, a2: 0, a3: a4[i]);
            if ( a2 == 13 )
              sub_28EB0(a1: a4[i]);
          }
          else
          {
            sub_1F660(a1: a4[i]);
          }
        }
        break;
    }
  }
  result = sub_1F310(a1: v6);
  dword_69CD0 = 1;
  if ( v13 != 0 )
    return free(a1: v13);
  return result;
}
