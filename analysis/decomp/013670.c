// sub_13670  @0x13670-0x137DE
// Hex-Rays decompilation, verbatim.
int __cdecl sub_13670(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v8; // [esp+0h] [ebp-2Ch]
  int v9; // [esp+4h] [ebp-28h]
  int i; // [esp+8h] [ebp-24h]
  int v11; // [esp+Ch] [ebp-20h]
  int v12; // [esp+10h] [ebp-1Ch]
  int v13; // [esp+14h] [ebp-18h]
  int v14; // [esp+18h] [ebp-14h]
  int v15; // [esp+1Ch] [ebp-10h]
  int v16; // [esp+20h] [ebp-Ch]
  int v17; // [esp+24h] [ebp-8h]

  v8 = 0;
  v9 = 0;
  v16 = 0;
  v14 = 24 * *(__int16 *)dword_60144;
  v15 = 24 * *(__int16 *)(dword_60144 + 2);
  if ( a4 == a1 )
  {
    if ( a5 <= a2 )
      v9 = 24;
    else
      v9 = -24;
  }
  else if ( a4 <= a1 )
  {
    v8 = 24;
  }
  else
  {
    v8 = -24;
  }
  v11 = dword_69CD4;
  v12 = dword_69CCC;
  dword_69CD4 = 24 * a4;
  dword_69CCC = 24 * a5;
  for ( i = 0; i < a6; ++i )
  {
    dword_69CD4 += v8;
    dword_69CCC += v9;
    if ( dword_69CD4 < v14 && dword_69CD4 >= 0 && dword_69CCC < v15 && dword_69CCC >= 0 )
    {
      v13 = sub_2D830();
      if ( v13 != -1 )
      {
        if ( (v17 = sub_2CFA0(a1: v13), a7 == 0) && *(_BYTE *)(v17 + 6) != 0 || a7 != 0 && *(_BYTE *)(v17 + 6) == 0 )
        {
          *(_BYTE *)(v16 + a3) = v13;
          ++v16;
        }
      }
    }
  }
  dword_69CD4 = v11;
  dword_69CCC = v12;
  return v16;
}
