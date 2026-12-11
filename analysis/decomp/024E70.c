// sub_24E70  @0x24E70-0x2510D
// Hex-Rays decompilation, verbatim.
int __cdecl sub_24E70(int a1, unsigned int a2, int a3, int a4)
{
  int result; // eax
  unsigned __int8 *v5; // [esp+0h] [ebp-20h]
  int v6; // [esp+4h] [ebp-1Ch]
  int v7; // [esp+8h] [ebp-18h]
  int i; // [esp+Ch] [ebp-14h]
  int v9; // [esp+10h] [ebp-10h]
  char v10; // [esp+14h] [ebp-Ch]
  int v11; // [esp+18h] [ebp-8h]

  result = sub_2CFA0(a1);
  v6 = result;
  if ( a2 < 8 )
    result = sub_2D930(a1: dword_643A8, a2: 0, a3, a4, a5: 0, a6: 17 * a2 + 8, a7: 0, a8: 0);
  for ( i = 0; i < 8; ++i )
  {
    v10 = *(_BYTE *)(2 * i + v6 + 10);
    if ( (v10 & 0x80) == 0 )
    {
      v9 = *(unsigned __int8 *)(2 * i + v6 + 11);
      v5 = (unsigned __int8 *)sub_18B30(a1: v9);
      if ( *v5 != 0 && *v5 <= 0x15u )
      {
        v11 = 29;
      }
      else if ( *v5 != 0 && *v5 <= 0x27u )
      {
        v11 = 30;
      }
      else
      {
        v11 = 31;
      }
      if ( (v10 & 0x40) != 0 )
        v11 += 4;
      sub_15B80(a1: a3 + a4 * (17 * i + 9) + 3, a2: a4, a3: v11);
      sub_1FF30(a1: dword_643D0, a2: v9 + 201, a3: a3 + a4 * (17 * i + 8) + 19, a4, a5: 208, a6: 0, a7: 109);
      v7 = a3 + a4 * (17 * i + 13) + 102;
      if ( *v5 != 0 && *v5 <= 0x15u )
      {
        sub_15B80(a1: v7, a2: a4, a3: 64);
        sub_17520(a1: a3 + a4 * (17 * i + 13) + 124, a2: a4, a3: *(__int16 *)(v5 + 1), a4: 4, a5: 0);
      }
      else if ( *v5 > 0x27u )
      {
        if ( v5[13] == 11 )
        {
          sub_15B80(a1: v7, a2: a4, a3: 62);
          sub_17520(a1: a3 + a4 * (17 * i + 13) + 124, a2: a4, a3: *((__int16 *)v5 + 7), a4: 4, a5: 0);
        }
        else if ( v5[13] == 12 )
        {
          sub_15B80(a1: v7, a2: a4, a3: 63);
          sub_17520(a1: a3 + a4 * (17 * i + 13) + 124, a2: a4, a3: *((__int16 *)v5 + 7), a4: 4, a5: 0);
        }
        else
        {
          sub_15B80(a1: v7, a2: a4, a3: 67);
        }
      }
      else
      {
        sub_15B80(a1: v7, a2: a4, a3: 65);
        sub_17520(a1: a3 + a4 * (17 * i + 13) + 124, a2: a4, a3: *(__int16 *)(v5 + 5), a4: 4, a5: 0);
      }
    }
    result = i;
  }
  return result;
}
