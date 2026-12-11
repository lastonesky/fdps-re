// sub_2D550  @0x2D550-0x2D7DF
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2D550(int a1, int a2)
{
  int result; // eax
  int v3; // ebx
  int v4; // eax
  int v5; // ebx
  int v6; // [esp+0h] [ebp-24h]
  int v7; // [esp+4h] [ebp-20h]
  int v8; // [esp+8h] [ebp-1Ch]
  int v9; // [esp+Ch] [ebp-18h]
  int v10; // [esp+10h] [ebp-14h]
  int v11; // [esp+14h] [ebp-10h]
  int i; // [esp+18h] [ebp-Ch]
  int v13; // [esp+1Ch] [ebp-8h]
  int v14; // [esp+20h] [ebp-4h]

  v8 = 24 * *(__int16 *)dword_60144;
  v9 = 24 * *(__int16 *)(dword_60144 + 2);
  v6 = a1 - dword_69CD4;
  result = a2 - dword_69CCC;
  v7 = a2 - dword_69CCC;
  if ( a1 != dword_69CD4 || v7 != 0 )
  {
    v3 = abs(a1: v6);
    v4 = abs(a1: v7);
    if ( v3 <= v4 )
    {
      v10 = (int)abs(a1: v7) / 24;
      v13 = v7 / v10;
      v11 = v6;
    }
    else
    {
      v10 = (int)abs(a1: v6) / 24;
      v11 = v6 / v10;
      v13 = v7;
    }
    for ( i = 0; ; ++i )
    {
      result = i;
      if ( i >= v10 )
        break;
      v14 = 0;
      v5 = abs(a1: v6);
      if ( v5 <= (int)abs(a1: v7) )
      {
        dword_69CCC += v13;
        dword_69CD4 += v11 / v10;
        v11 = v11 % v10 + v6;
      }
      else
      {
        dword_69CD4 += v11;
        dword_69CCC += v13 / v10;
        v13 = v13 % v10 + v7;
      }
      if ( dword_69CCC - dword_69CE0 > 144 )
      {
        dword_69CE0 = dword_69CCC - 144;
        if ( dword_69CCC - 144 + 192 > v9 )
          dword_69CE0 = v9 - 192;
        v14 = 1;
      }
      if ( dword_69CCC - dword_69CE0 < 24 )
      {
        dword_69CE0 = dword_69CCC - 24;
        if ( dword_69CCC - 24 < 0 )
          dword_69CE0 = 0;
        v14 = 1;
      }
      if ( dword_69CD4 - dword_69CE4 > 216 )
      {
        dword_69CE4 = dword_69CD4 - 216;
        if ( dword_69CD4 - 216 + 312 > v8 )
          dword_69CE4 = v8 - 312;
        v14 = 1;
      }
      if ( dword_69CD4 - dword_69CE4 < 24 )
      {
        dword_69CE4 = dword_69CD4 - 24;
        if ( dword_69CD4 - 24 < 0 )
          dword_69CE4 = 0;
        v14 = 1;
      }
      if ( dword_69CD0 != 0 || v14 == 1 )
        sub_2BC40();
    }
  }
  return result;
}
