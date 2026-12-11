// sub_1D960  @0x1D960-0x1DCF8
// Hex-Rays decompilation, verbatim.
void __cdecl sub_1D960(int a1, int a2, int a3)
{
  _BYTE *v3; // edx
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int i; // [esp+0h] [ebp-1Ch]
  int v12; // [esp+4h] [ebp-18h]
  int v13; // [esp+8h] [ebp-14h]
  int v14; // [esp+14h] [ebp-8h] BYREF
  int v15; // [esp+18h] [ebp-4h]

  if ( a2 != 0 )
  {
    v15 = sub_2CFA0(a1);
    sub_56523(a1: v15);
    for ( i = 0; i < a2; ++i )
    {
      v12 = *(__int16 *)(a3 + 3 * i + 1);
      v3 = (_BYTE *)(3 * i + a3);
      v13 = (unsigned __int8)*v3;
      if ( *v3 != 0 )
      {
        if ( v13 == 1 )
        {
          if ( *(_BYTE *)(v15 + 6) != 2 || sub_109B0(a1) != 0 )
            return;
          sub_20580(a1: *(unsigned __int8 *)(v15 + 7));
          dword_64038 = v12;
          sub_1FF30(a1: dword_643D0, a2: 489, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
          v10 = sub_203A0(a1: 1, a2: 50);
          sub_207F0(a1: v10);
          dword_643B8 += dword_64038;
        }
        else if ( v13 == 2 )
        {
          funcs_12A33[v12](a1);
        }
        else if ( (unsigned __int8)*v3 >= 3u )
        {
          if ( v12 != 255 && v12 != -1 )
            sub_1FF30(a1: dword_60124, a2: v12, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
          if ( v13 == 4 )
          {
            dword_69DA0 = 2;
          }
          else if ( v13 == 5 )
          {
            dword_69DA0 = 1;
          }
        }
      }
      else
      {
        if ( *(_BYTE *)(v15 + 6) != 2 || sub_109B0(a1) != 0 )
          return;
        dword_64030 = v12 + 201;
        sub_20580(a1: *(unsigned __int8 *)(v15 + 7));
        sub_1FF30(a1: dword_643D0, a2: 486, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
        if ( sub_25CF0(a1, a2: v12) == -1 )
        {
          v5 = sub_203A0(a1: 1, a2: 30);
          sub_207F0(a1: v5);
          j___delay(a1: 100);
          sub_20580(a1: *(unsigned __int8 *)(v15 + 7));
          v6 = sub_1FF30(a1: dword_643D0, a2: 487, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
          v7 = sub_17980(a1: v6);
          if ( v7 != 0 )
          {
            sub_207F0(a1: v7);
            sub_20580(a1: *(unsigned __int8 *)(v15 + 7));
            sub_1FF30(a1: dword_643D0, a2: 488, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
            v9 = sub_203A0(a1: 1, a2: 50);
            sub_207F0(a1: v9);
          }
          else
          {
            sub_207F0(a1: 0);
            v14 = 0;
            if ( sub_25990(a1, a2: 0, a3: &v14) == -1 )
            {
              j___delay(a1: 100);
              sub_20580(a1: *(unsigned __int8 *)(v15 + 7));
              sub_1FF30(a1: dword_643D0, a2: 488, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
              v8 = sub_203A0(a1: 1, a2: 50);
              sub_207F0(a1: v8);
            }
            else
            {
              sub_251D0(a1, a2: v14);
              sub_25C90(a1, a2: v14);
              sub_25CF0(a1, a2: v12);
            }
          }
        }
        else
        {
          v4 = sub_203A0(a1: 1, a2: 30);
          sub_207F0(a1: v4);
        }
      }
    }
    sub_56523(a1: i);
  }
}
