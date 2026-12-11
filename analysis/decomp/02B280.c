// sub_2B280  @0x2B280-0x2B785
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2B280(int a1, int a2, unsigned __int8 *a3)
{
  unsigned __int8 *v4; // [esp+0h] [ebp-7Ch]
  int v5; // [esp+30h] [ebp-4Ch]
  int i; // [esp+34h] [ebp-48h]
  int v7; // [esp+38h] [ebp-44h]
  int v8; // [esp+3Ch] [ebp-40h]
  int v9; // [esp+40h] [ebp-3Ch]
  int v10; // [esp+44h] [ebp-38h]
  int v11; // [esp+48h] [ebp-34h]
  int v12; // [esp+4Ch] [ebp-30h]
  int v13; // [esp+50h] [ebp-2Ch]
  int v14; // [esp+58h] [ebp-24h]
  int v16; // [esp+60h] [ebp-1Ch]
  _BYTE *v17; // [esp+64h] [ebp-18h]
  int v18; // [esp+68h] [ebp-14h]
  int v19; // [esp+6Ch] [ebp-10h]
  int v20; // [esp+70h] [ebp-Ch]
  char v21; // [esp+78h] [ebp-4h]

  v8 = 0;
  v18 = 0;
  v12 = 24 * *(__int16 *)dword_60144;
  v13 = 24 * *(__int16 *)(dword_60144 + 2);
  if ( a1 == 6 )
  {
    v10 = a2;
    a2 = 0;
  }
  v9 = dword_69CD0;
  if ( dword_69CD0 > 1 )
    v9 = dword_69CD0 - 1;
  if ( a2 != 0 )
  {
    v7 = *a3;
    if ( *(_BYTE *)(80 * v7 + dword_69CD8 + 7) != 121 )
      sub_2D550(
        a1: 24 * *(unsigned __int8 *)(80 * v7 + dword_69CD8),
        a2: 24 * *(unsigned __int8 *)(80 * v7 + dword_69CD8 + 1));
  }
  v17 = (_BYTE *)sub_56509();
  *v17 = -1;
  while ( v18 == 0 )
  {
    sub_309C0();
    v5 = (unsigned __int8)*v17;
    if ( v5 == v16 )
    {
      ++v11;
    }
    else
    {
      v16 = (unsigned __int8)*v17;
      v11 = 0;
    }
    if ( v5 == 1 || v5 == 83 )
    {
      v18 = -1;
      *v17 = -1;
    }
    else if ( v5 == 57 || v5 == 28 )
    {
      if ( a1 == 6 )
      {
        v21 = 0;
        for ( i = 0; i < dword_60150; ++i )
        {
          if ( 24 * *(unsigned __int8 *)(80 * i + dword_69CD8) == dword_69CD4
            && 24 * *(unsigned __int8 *)(80 * i + dword_69CD8 + 1) == dword_69CCC
            && sub_109B0(a1: i) == 0 )
          {
            v21 = 1;
          }
        }
        if ( v21 == 0 )
        {
          v14 = sub_18B60(a1: *(unsigned __int8 *)(80 * v10 + dword_69CD8 + 32) + 1);
          sub_2B790(a1: dword_69CD4 / 24, a2: dword_69CCC / 24);
          if ( *(unsigned __int8 *)(v14 + (unsigned __int8)byte_69D09) < 0x14u )
            return 1;
        }
      }
      else if ( a1 != 5 )
      {
        sub_2B790(a1: dword_69CD4 / 24, a2: dword_69CCC / 24);
        if ( (unsigned __int8)byte_69D0C != 255 )
        {
          if ( a1 == 4 )
            return 1;
          if ( sub_109F0(a1: dword_69CD4 / 24, a2: dword_69CCC / 24, a3: v9, a4: 0, a5: a1) != 0 )
            v18 = 1;
        }
      }
    }
    else if ( (v5 == 44 || v5 == 76) && a2 != 0 )
    {
      if ( ++v8 == a2 )
        v8 = 0;
      v4 = (unsigned __int8 *)(80 * a3[v8] + dword_69CD8);
      sub_2D550(a1: 24 * *v4, a2: 24 * v4[1]);
    }
    if ( v11 == 0 || v11 > 5 )
    {
      if ( v5 == 72 && dword_69CCC >= 24 )
      {
        dword_69CCC -= 24;
        sub_2A1C0(a1: aBeepWav_1);
      }
      else if ( v5 == 80 && v13 - 24 > dword_69CCC )
      {
        dword_69CCC += 24;
        sub_2A1C0(a1: aBeepWav_1);
      }
      else if ( v5 == 75 && dword_69CD4 >= 24 )
      {
        dword_69CD4 -= 24;
        sub_2A1C0(a1: aBeepWav_1);
      }
      else if ( v5 == 77 && v12 - 24 > dword_69CD4 )
      {
        dword_69CD4 += 24;
        sub_2A1C0(a1: aBeepWav_1);
      }
    }
    v20 = dword_69CD4 - dword_69CE4;
    v19 = dword_69CCC - dword_69CE0;
    if ( dword_69CE4 >= 24 && v20 < 24 )
      dword_69CE4 -= 24;
    if ( v20 > 264 && v12 - 312 > dword_69CE4 )
      dword_69CE4 += 24;
    if ( dword_69CE0 >= 24 && v19 < 24 )
      dword_69CE0 -= 24;
    if ( v19 > 144 && v13 - 192 > dword_69CE0 )
      dword_69CE0 += 24;
    sub_2BC40();
  }
  return v18;
}
