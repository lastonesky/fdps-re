// sub_1FF30  @0x1FF30-0x2039E
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1FF30(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  _BYTE v12[12]; // [esp+0h] [ebp-3Ch] BYREF
  int v13; // [esp+Ch] [ebp-30h]
  int v14; // [esp+10h] [ebp-2Ch]
  int v15; // [esp+14h] [ebp-28h]
  int i; // [esp+18h] [ebp-24h]
  int v17; // [esp+1Ch] [ebp-20h]
  int v18; // [esp+20h] [ebp-1Ch]
  int v19; // [esp+24h] [ebp-18h]
  int v20; // [esp+28h] [ebp-14h]
  unsigned __int8 *v21; // [esp+2Ch] [ebp-10h] BYREF
  int v22; // [esp+34h] [ebp-8h]
  unsigned __int8 v23; // [esp+38h] [ebp-4h]
  __int16 *v24; // [esp+50h] [ebp+14h]

  v13 = 0;
  v17 = dword_6404F;
  v19 = 0;
  v20 = a3;
  v24 = (__int16 *)(*(__int16 *)(a1 + 2 * a2) + a1);
  while ( *v24 != -1 )
  {
    v7 = *v24;
    v14 = v7;
    if ( v7 == -2 )
    {
      v20 = ++v13 * v17 * a4 + a3;
      ++v24;
    }
    else
    {
      switch ( v14 )
      {
        case -3:
          sub_56523(a1: v7);
          sub_203A0(a1: 1, a2: 100);
          v22 = malloc(a1: 86400);
          if ( byte_60070 != 0 )
          {
            sub_2F080(a1: 656644, a2: 320, a3: v22 + 8664, a4: 360, a5: 312, a6: 192);
            sub_2D930(a1: dword_69D84, a2: 0, a3: v22, a4: 360, a5: 24, a6: 141, a7: 0, a8: 0);
          }
          else
          {
            sub_2BCF0(a1: v22);
            sub_2D930(a1: dword_643B4, a2: 0, a3: v22, a4: 360, a5: 29, a6: 140, a7: 0, a8: 0);
          }
          if ( dword_60120 != 0 )
            sub_5664B(a1: dword_60120, a2: v22 + 39632, a3: 125, a4: 100, a5: 360, a6: 0, a7: 0);
          while ( (inp(a1: 986) & 8) == 0 )
            ;
          while ( (inp(a1: 986) & 8) != 0 )
            ;
          sub_2F080(a1: v22 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
          free(a1: v22);
          v13 = 0;
          if ( byte_60070 != 0 )
            a3 = 697300;
          else
            a3 = 697418;
          v20 = a3;
          ++v24;
          break;
        case -4:
          v20 = sub_1FF30(a1: dword_643D0, a2: dword_64030, a3: v20, a4, a5: 208, a6: 0, a7: 109);
          ++v24;
          break;
        case -5:
          v20 = sub_1FF30(a1: dword_643D0, a2: dword_64034, a3: v20, a4, a5: 208, a6: 0, a7: 109);
          ++v24;
          break;
        case -6:
          sprintf(a1: v12, a2: "%d", dword_64038);
          v23 = strlen(a1: v12);
          for ( i = 0; v23 > i; ++i )
          {
            sub_1FD50(a1: v20, a2: a4, a3: dword_643D4, a4: (unsigned __int8)v12[i] - 48, a5, a6, a7);
            v20 += 16;
          }
          ++v24;
          break;
        case -17:
          if ( v19 != 0 )
          {
            v8 = sub_203A0(a1: 1, a2: 100);
            sub_207F0(a1: v8);
          }
          v15 = v24[1];
          v18 = sub_2D9B0(a1: v15, a2: &v21);
          if ( v21 != nullptr )
            v15 = v21[7];
          if ( v18 == -1 )
            sub_20A40(a1: -1, a2: 0, a3: v15);
          else
            sub_20A40(a1: *v21, a2: v21[1], a3: v15);
          v13 = 0;
          a3 = 697418;
          v20 = 697418;
          v24 += 2;
          v19 = 1;
          break;
        case -18:
          if ( v19 != 0 )
          {
            v9 = sub_203A0(a1: 1, a2: 100);
            sub_207F0(a1: v9);
          }
          v18 = v24[1];
          v21 = (unsigned __int8 *)sub_2CFA0(a1: v18);
          v15 = v21[7];
          sub_20A40(a1: *v21, a2: v21[1], a3: v15);
          v13 = 0;
          a3 = 697418;
          v20 = 697418;
          v24 += 2;
          v19 = 1;
          break;
        default:
          sub_1FD50(a1: v20, a2: a4, a3: dword_643D4, a4: v14, a5, a6, a7);
          v20 += dword_6404B;
          ++v24;
          break;
      }
    }
  }
  if ( v19 != 0 )
  {
    v10 = sub_203A0(a1: 1, a2: 100);
    sub_207F0(a1: v10);
  }
  return v20;
}
