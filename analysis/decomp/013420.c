// sub_13420  @0x13420-0x1366A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_13420(int a1, int a2)
{
  _BYTE v3[32]; // [esp+0h] [ebp-7Ch] BYREF
  _BYTE v4[20]; // [esp+20h] [ebp-5Ch] BYREF
  _BYTE *v5; // [esp+34h] [ebp-48h]
  unsigned __int8 *v6; // [esp+38h] [ebp-44h]
  int v7; // [esp+3Ch] [ebp-40h]
  unsigned __int8 *v8; // [esp+40h] [ebp-3Ch]
  int v9; // [esp+44h] [ebp-38h]
  int i; // [esp+48h] [ebp-34h]
  int v11; // [esp+4Ch] [ebp-30h]
  int v12; // [esp+50h] [ebp-2Ch]
  int v13; // [esp+54h] [ebp-28h]
  int j; // [esp+58h] [ebp-24h]
  int v15; // [esp+5Ch] [ebp-20h]
  int v16; // [esp+60h] [ebp-1Ch]
  int v17; // [esp+64h] [ebp-18h]
  int v18; // [esp+68h] [ebp-14h]
  int v19; // [esp+6Ch] [ebp-10h]
  int v20; // [esp+70h] [ebp-Ch]
  int v21; // [esp+74h] [ebp-8h]

  dword_63F88 = 0;
  v7 = sub_18B60(a1: 0);
  v8 = (unsigned __int8 *)sub_2CFA0(a1);
  v11 = *v8;
  v12 = v8[1];
  v20 = *((__int16 *)v8 + 34);
  v9 = sub_27810(a1, a2: v4);
  if ( v9 == 0 || v8[39] != 0 )
    return 0;
  v5 = (_BYTE *)malloc(a1: 400);
  for ( i = 0; i < v9; ++i )
  {
    v6 = (unsigned __int8 *)sub_18BC0(a1: (unsigned __int8)v4[i]);
    if ( v6[5] <= v20 )
    {
      sub_10DE0(a1: v7, a2: v11, a3: v12, a4: v6[3]);
      v13 = sub_11DA0(a1: v5);
      sub_10B20();
      for ( j = 0; j < v13; ++j )
      {
        v15 = (unsigned __int8)v5[2 * j];
        v16 = (unsigned __int8)v5[2 * j + 1];
        if ( a2 != 0 )
          v17 = v6[6];
        else
          v17 = v6[6] == 0;
        v18 = sub_11E50(a1: v15, a2: v16, a3: (int)v3, a4: v6[4], a5: 0, a6: v17);
        sub_10B20();
        if ( v18 != 0 )
        {
          v19 = sub_13920(a1: (unsigned __int8)v4[i], a2: v18, a3: v3);
          if ( v19 > dword_63F88 || v19 == dword_63F88 && *(__int16 *)v6 > v21 )
          {
            dword_63F88 = v19;
            dword_63F9C = v15;
            dword_63FA0 = v16;
            dword_63F90 = (unsigned __int8)v4[i];
            v21 = *(__int16 *)v6;
          }
        }
      }
    }
  }
  free(a1: v5);
  return 0;
}
