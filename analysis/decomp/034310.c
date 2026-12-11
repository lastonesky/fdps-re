// sub_34310  @0x34310-0x34977
// Hex-Rays decompilation, verbatim.
int __cdecl sub_34310(int a1)
{
  int result; // eax
  int v2; // eax
  _DWORD v3[10]; // [esp+0h] [ebp-70h] BYREF
  _DWORD v4[10]; // [esp+28h] [ebp-48h] BYREF
  int v5; // [esp+50h] [ebp-20h]
  int v6; // [esp+54h] [ebp-1Ch]
  int v7; // [esp+58h] [ebp-18h]
  int i; // [esp+5Ch] [ebp-14h]
  int v9; // [esp+60h] [ebp-10h]
  int v10; // [esp+64h] [ebp-Ch]
  _BYTE *v11; // [esp+68h] [ebp-8h]
  unsigned __int8 *v12; // [esp+6Ch] [ebp-4h]

  v7 = 0;
  sub_322E0(a1, a2: 1);
  result = sub_322E0(a1, a2: 0);
  while ( v7 == 0 )
  {
    v5 = 0;
    for ( i = 0; i < dword_64114; ++i )
    {
      v10 = sub_2CFA0(a1: i);
      if ( *(unsigned __int8 *)(v10 + 33) >= 0x14u && *(unsigned __int8 *)(v10 + 7) < 9u )
      {
        v3[v5] = i;
        if ( *(_BYTE *)(v10 + 7) != 0 || sub_34290(a1: i, a2: 219) == -1 )
        {
          if ( sub_34290(a1: i, a2: 224) == -1 )
          {
            if ( sub_34290(a1: i, a2: 225) == -1 )
              v4[v5] = 0;
            else
              v4[v5] = 2;
          }
          else
          {
            v4[v5] = 1;
          }
        }
        else
        {
          v4[v5] = 3;
        }
        ++v5;
      }
    }
    if ( v5 != 0 )
    {
      v6 = sub_35030(a1: v5, a2: v3, a3: v4);
      result = sub_322E0(a1, a2: 1);
      if ( v6 == -1 )
      {
        v7 = 1;
      }
      else
      {
        sub_322E0(a1, a2: 0);
        v10 = sub_2CFA0(a1: v3[v6]);
        v11 = (_BYTE *)sub_18C20(a1: *(unsigned __int8 *)(v10 + 8));
        dword_64030 = *(unsigned __int8 *)(v10 + 7) + 1;
        dword_64034 = (unsigned __int8)v11[3 * v4[v6] + 1] + 161;
        v2 = sub_1FF30(a1: dword_643D0, a2: 533, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
        if ( sub_17980(a1: v2) != 0 )
        {
          sub_322E0(a1, a2: 1);
          result = sub_322E0(a1, a2: 0);
        }
        else
        {
          sub_322E0(a1, a2: 1);
          sub_34980(a1: v3[v6], a2: v4[v6]);
          memmove(a1: 655360, a2: a1, a3: 64000);
          if ( v4[v6] != 0 && *v11 != v11[3 * v4[v6]] )
          {
            if ( v4[v6] == 3 )
            {
              v9 = sub_34290(a1: v3[v6], a2: 219);
            }
            else if ( v4[v6] == 1 )
            {
              v9 = sub_34290(a1: v3[v6], a2: 224);
            }
            else
            {
              v9 = sub_34290(a1: v3[v6], a2: 225);
            }
            sub_25C90(a1: v3[v6], a2: v9);
          }
          sub_322E0(a1, a2: 0);
          sub_1FF30(a1: dword_643D0, a2: 534, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
          dword_64038 = (unsigned __int8)v11[3 * v4[v6] + 2];
          sub_1FF30(a1: dword_643D0, a2: 535, a3: 703380, a4: 320, a5: 208, a6: 0, a7: 109);
          *(_BYTE *)(v10 + 59) += dword_64038;
          sub_322E0(a1, a2: 1);
          sub_322E0(a1, a2: 0);
          v12 = (unsigned __int8 *)sub_18AD0(a1: (unsigned __int8)v11[3 * v4[v6]]);
          dword_64038 = v12[1];
          *(_WORD *)(v10 + 55) += dword_64038;
          sub_1FF30(a1: dword_643D0, a2: 536, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
          dword_64038 = v12[3];
          *(_WORD *)(v10 + 57) += dword_64038;
          sub_1FF30(a1: dword_643D0, a2: 537, a3: 703380, a4: 320, a5: 208, a6: 0, a7: 109);
          dword_64038 = v12[5];
          *(_WORD *)(v10 + 62) += dword_64038;
          sub_1FF30(a1: dword_643D0, a2: 538, a3: 709460, a4: 320, a5: 208, a6: 0, a7: 109);
          sub_322E0(a1, a2: 1);
          sub_322E0(a1, a2: 0);
          dword_64038 = v12[7];
          *(_WORD *)(v10 + 64) += dword_64038;
          *(_WORD *)(v10 + 66) += dword_64038;
          sub_1FF30(a1: dword_643D0, a2: 539, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
          dword_64038 = v12[9];
          *(_WORD *)(v10 + 68) += dword_64038;
          *(_WORD *)(v10 + 70) += dword_64038;
          sub_1FF30(a1: dword_643D0, a2: 540, a3: 703380, a4: 320, a5: 208, a6: 0, a7: 109);
          *(_BYTE *)(v10 + 33) = 1;
          sub_24D40(a1: v3[v6]);
          sub_322E0(a1, a2: 1);
          result = sub_322E0(a1, a2: 0);
        }
      }
    }
    else
    {
      sub_1FF30(a1: dword_643D0, a2: 532, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
      result = sub_322E0(a1, a2: 1);
      v7 = 1;
    }
  }
  return result;
}
