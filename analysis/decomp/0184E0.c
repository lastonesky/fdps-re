// sub_184E0  @0x184E0-0x1891E
// Hex-Rays decompilation, verbatim.
int __cdecl sub_184E0(int a1)
{
  int result; // eax
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // [esp+0h] [ebp-24h]
  int v12; // [esp+4h] [ebp-20h]
  int v13; // [esp+8h] [ebp-1Ch]
  int v14; // [esp+10h] [ebp-14h]
  int v15; // [esp+14h] [ebp-10h]
  char v16; // [esp+18h] [ebp-Ch]
  int v17; // [esp+20h] [ebp-4h] BYREF

  v17 = 0;
  sub_2B790(a1: dword_69CD4 / 24, a2: dword_69CCC / 24);
  v12 = word_69D06;
  result = byte_69D08 & 0x60;
  v16 = result;
  if ( (byte_69D08 & 0x60) != 0 && result != 96 )
  {
    result = word_69D06;
    if ( byte_640D8[word_69D06] == 0 )
    {
      v11 = sub_2CFA0(a1);
      sub_20580(a1: *(unsigned __int8 *)(v11 + 7));
      if ( (v16 & 0x60) == 0x20 )
        v2 = sub_1FF30(a1: dword_643D0, a2: 522, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      else
        v2 = sub_1FF30(a1: dword_643D0, a2: 523, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      v3 = sub_17980(a1: v2);
      if ( v3 != 0 )
      {
        sub_207F0(a1: v3);
        sub_20580(a1: *(unsigned __int8 *)(v11 + 7));
        v10 = sub_1FF30(a1: dword_643D0, a2: 524, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
        return sub_207F0(a1: v10);
      }
      else
      {
        sub_2A1C0(a1: aChessWav_0);
        v14 = *(__int16 *)(dword_6013C + 3 * v12 + 84);
        if ( *(_BYTE *)(3 * v12 + dword_6013C + 83) != 0 )
        {
          if ( *(_BYTE *)(3 * v12 + dword_6013C + 83) == 1 )
          {
            sub_207F0(a1: *(unsigned __int8 *)(3 * v12 + dword_6013C + 83));
            sub_20580(a1: *(unsigned __int8 *)(v11 + 7));
            dword_64038 = v14;
            if ( v14 != 0 )
              v8 = sub_1FF30(a1: dword_643D0, a2: 530, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
            else
              v8 = sub_1FF30(a1: dword_643D0, a2: 529, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
            sub_207F0(a1: v8);
            dword_643B8 += dword_64038;
            byte_640D8[v12] = 1;
            return sub_2E6A0(a1: v12);
          }
          else
          {
            v9 = j___delay(a1: 200);
            sub_207F0(a1: v9);
            return funcs_12A33[v14](a1);
          }
        }
        else
        {
          dword_64030 = v14 + 201;
          sub_207F0(a1: v14 + 201);
          sub_20580(a1: *(unsigned __int8 *)(v11 + 7));
          sub_1FF30(a1: dword_643D0, a2: 525, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
          if ( sub_25CF0(a1, a2: v14) == -1 )
          {
            v5 = sub_1FF30(a1: dword_643D0, a2: 526, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
            v13 = sub_17980(a1: v5);
            sub_207F0(a1: v13);
            if ( v13 != 0 )
            {
              sub_20580(a1: *(unsigned __int8 *)(v11 + 7));
              v7 = sub_1FF30(a1: dword_643D0, a2: 528, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
              return sub_207F0(a1: v7);
            }
            else
            {
              if ( sub_25990(a1, a2: 0, a3: &v17) == -1 )
              {
                sub_20580(a1: *(unsigned __int8 *)(v11 + 7));
                v6 = sub_1FF30(a1: dword_643D0, a2: 528, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
              }
              else
              {
                v15 = sub_251D0(a1, a2: v17);
                sub_25C90(a1, a2: v17);
                sub_25CF0(a1, a2: v14);
                *(_WORD *)(3 * v12 + dword_6013C + 84) = v15;
                sub_20580(a1: *(unsigned __int8 *)(v11 + 7));
                dword_64034 = v15 + 201;
                v6 = sub_1FF30(a1: dword_643D0, a2: 527, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
              }
              return sub_207F0(a1: v6);
            }
          }
          else
          {
            byte_640D8[v12] = 1;
            v4 = sub_207F0(a1: v12);
            return sub_2E6A0(a1: v4);
          }
        }
      }
    }
  }
  return result;
}
