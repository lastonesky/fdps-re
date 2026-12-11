// sub_2DA80  @0x2DA80-0x2DD15
// Hex-Rays decompilation, verbatim.
unsigned int __cdecl sub_2DA80(int a1)
{
  unsigned int result; // eax
  int v2; // [esp+10h] [ebp-20h]
  unsigned int v3; // [esp+1Ch] [ebp-14h]
  int v4; // [esp+20h] [ebp-10h]
  int v5; // [esp+28h] [ebp-8h]
  int v6; // [esp+2Ch] [ebp-4h]

  v5 = (dword_69CD4 - dword_69CE4) / 24;
  result = (dword_69CCC - dword_69CE0) / 24;
  v6 = result;
  if ( byte_60158 != 0 && byte_60159 != 0 )
  {
    sub_2B790(a1: dword_69CD4 / 24, a2: dword_69CCC / 24);
    if ( v6 > 4 && v5 < 2 )
    {
      word_6016C = 292;
    }
    else if ( v6 > 4 && v5 > 10 )
    {
      word_6016C = 25;
    }
    sub_2D930(a1: dword_643C0, a2: 0, a3: a1, a4: 360, a5: word_6016C, a6: 160, a7: 0, a8: 0);
    sub_2D930(a1: dword_69C20[0], a2: word_69D04, a3: a1, a4: 360, a5: word_6016C + 9, a6: 175, a7: 0, a8: 0);
    sub_17520(a1: a1 + word_6016C + 59059, a2: 360, a3: dword_60040[(unsigned __int8)byte_69D09], a4: 0, a5: 1);
    sub_17520(a1: a1 + word_6016C + 73099, a2: 360, a3: dword_60058[(unsigned __int8)byte_69D09], a4: 0, a5: 1);
    result = sub_2D830();
    if ( result != -1 )
    {
      v2 = 80 * result + dword_69CD8;
      v3 = ((unsigned int)dword_69D64 >> 2) & 3;
      if ( v3 == 3 )
        v3 = 1;
      sub_5664B(
        a1: dword_60138 + *(_DWORD *)(dword_60138 + 4 * (12 * *(unsigned __int8 *)(v2 + 2) + v3)),
        a2: a1 + word_6016C + 63009,
        a3: 24,
        a4: 24,
        a5: 360,
        a6: 0,
        a7: 0);
      v4 = *(__int16 *)(v2 + 64);
      if ( v4 != *(__int16 *)(v2 + 66) )
        dword_6000C = 3;
      result = sub_17520(a1: a1 + word_6016C + 68409, a2: 360, a3: v4, a4: 4, a5: 0);
      dword_6000C = 0;
    }
  }
  return result;
}
