// sub_10760  @0x10760-0x109AF
// Hex-Rays decompilation, verbatim.
int sub_10760()
{
  int result; // eax
  int v1; // ebx
  int v2; // ebx
  int i; // [esp+0h] [ebp-34h]
  int v4; // [esp+4h] [ebp-30h]
  int v5; // [esp+8h] [ebp-2Ch]
  int k; // [esp+Ch] [ebp-28h]
  int j; // [esp+10h] [ebp-24h]
  int v8; // [esp+14h] [ebp-20h]
  int v9; // [esp+18h] [ebp-1Ch]
  char v10; // [esp+1Ch] [ebp-18h]
  char v11; // [esp+20h] [ebp-14h]
  signed int v12; // [esp+24h] [ebp-10h]
  int m; // [esp+28h] [ebp-Ch]
  int v14; // [esp+2Ch] [ebp-8h]
  _BYTE v15[4]; // [esp+30h] [ebp-4h] BYREF

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_60150 )
      break;
    v14 = sub_2CFA0(a1: i);
    if ( (*(_BYTE *)(v14 + 7) == 85 || *(_BYTE *)(v14 + 7) == 106) && sub_109B0(a1: i) != 0 )
    {
      sub_10B20();
      sub_10B90(a1: 0);
      sub_10B90(a1: 1);
      v4 = *(__int16 *)dword_60144;
      v5 = *(__int16 *)(dword_60144 + 2);
      if ( *(_BYTE *)(v14 + 7) == 85 )
      {
        v8 = 5;
        v9 = 12;
      }
      else
      {
        v8 = 15;
        v9 = 13;
      }
      v12 = 255;
      for ( j = 0; j < v5; ++j )
      {
        for ( k = 0; k < v4; ++k )
        {
          if ( (*(_BYTE *)(dword_60144 + 2 * (k + v4 * j) + 4) & 0x40) == 0 )
          {
            v1 = abs(a1: k - v8);
            if ( (int)(v1 + abs(a1: j - v9)) <= v12 )
            {
              sub_2B790(a1: k, a2: j);
              if ( (unsigned __int8)byte_69D09 < 5u )
              {
                v2 = abs(a1: k - v8);
                v12 = abs(a1: j - v9) + v2;
                v10 = k;
                v11 = j;
              }
            }
          }
        }
      }
      *(_BYTE *)v14 = v10;
      *(_BYTE *)(v14 + 1) = v11;
      sub_2D7E0(a1: i);
      for ( m = 64; m >= 0; --m )
      {
        sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: m, a5: m, a6: m);
        j___delay(a1: 4);
      }
      v15[0] = i;
      sub_26DD0(a1: 1, a2: (int)v15, a3: aPosionSaf);
      *(_BYTE *)(v14 + 5) = 0;
      *(_WORD *)(v14 + 64) = *(_WORD *)(v14 + 66);
      sub_10B20();
    }
  }
  return result;
}
