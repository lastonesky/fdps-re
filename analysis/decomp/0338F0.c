// sub_338F0  @0x338F0-0x33CEB
// Hex-Rays decompilation, verbatim.
int __cdecl sub_338F0(int a1, unsigned __int8 a2)
{
  int result; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  unsigned __int8 *v6; // [esp+0h] [ebp-38h]
  int v7; // [esp+4h] [ebp-34h]
  int v8; // [esp+8h] [ebp-30h]
  int v9; // [esp+Ch] [ebp-2Ch]
  int v10; // [esp+14h] [ebp-24h]
  int v11; // [esp+18h] [ebp-20h]
  int v12; // [esp+20h] [ebp-18h]
  int v13; // [esp+24h] [ebp-14h]
  int v14; // [esp+28h] [ebp-10h]
  char v15; // [esp+2Ch] [ebp-Ch]
  _BOOL1 v16; // [esp+30h] [ebp-8h]
  char v17; // [esp+34h] [ebp-4h]

  v7 = 0;
  result = sub_322E0(a1, a2: 1);
  while ( v7 != -1 )
  {
    sub_322E0(a1, a2: 0);
    sub_320E0(a1: 688648, a2: 320);
    result = sub_32480(a1: a2);
    v7 = result;
    if ( result != -1 )
    {
      v6 = (unsigned __int8 *)sub_18B30(a1: result);
      v9 = *v6;
      sub_322E0(a1, a2: 0);
      sub_320E0(a1: 688648, a2: 320);
      result = sub_329B0(a1: v7);
      v8 = result;
      v12 = 0;
      if ( result != -1 )
      {
        v16 = sub_25FB0(a1: result, a2: v7) != 0;
        sub_322E0(a1, a2: 0);
        sub_320E0(a1: 688648, a2: 320);
        v10 = sub_25110(a1: v8, a2: v9 > 21);
        v17 = 0;
        dword_64038 = *(unsigned __int16 *)(v6 + 19);
        if ( v10 != -1 && sub_25FB0(a1: v8, a2: v7) != 0 )
        {
          v12 = 38;
          v11 = sub_251D0(a1: v8, a2: v10);
          v14 = sub_18B30(a1: v11);
          dword_64030 = *(unsigned __int8 *)(sub_23920(a1: v8) + 8) + 1;
          dword_64034 = v11 + 201;
          v3 = sub_1FF30(a1: dword_643D0, a2: 502, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
          if ( sub_17980(a1: v3) == 0 )
          {
            v17 = 1;
            dword_64038 -= (3 * *(unsigned __int16 *)(v14 + 19)) >> 2;
          }
        }
        if ( v17 == 0 && sub_25210(a1: v8) == 8 )
        {
          result = sub_1FF30(a1: dword_643D0, a2: 506, a3: 320 * v12 + 697300, a4: 320, a5: 208, a6: 0, a7: 109);
        }
        else
        {
          v15 = 0;
          if ( dword_64038 <= 0 )
          {
            dword_64038 = -dword_64038;
            v5 = sub_1FF30(a1: dword_643D0, a2: 505, a3: 320 * v12 + 697300, a4: 320, a5: 208, a6: 0, a7: 109);
            result = sub_17980(a1: v5);
            if ( result == 0 )
            {
              sub_2A1C0(a1: aIncomWav);
              dword_643B8 += dword_64038;
              sub_320E0(a1: 688648, a2: 320);
              result = j___delay(a1: 200);
              v15 = 1;
            }
          }
          else if ( dword_64038 > dword_643B8 )
          {
            result = sub_1FF30(a1: dword_643D0, a2: 531, a3: 320 * v12 + 697300, a4: 320, a5: 208, a6: 0, a7: 109);
          }
          else
          {
            v4 = sub_1FF30(a1: dword_643D0, a2: 504, a3: 320 * v12 + 697300, a4: 320, a5: 208, a6: 0, a7: 109);
            result = sub_17980(a1: v4);
            if ( result == 0 )
            {
              sub_2A1C0(a1: aIncomWav);
              dword_643B8 -= dword_64038;
              sub_320E0(a1: 688648, a2: 320);
              result = j___delay(a1: 200);
              v15 = 1;
            }
          }
          if ( v15 != 0 )
          {
            if ( v17 != 0 )
              sub_25C90(a1: v8, a2: v10);
            sub_25CF0(a1: v8, a2: v7);
            if ( v16 )
            {
              v13 = sub_25210(a1: v8);
              sub_26040(a1: v8, a2: v13 - 1);
            }
            result = sub_24D40(a1: v8);
          }
        }
      }
    }
  }
  return result;
}
