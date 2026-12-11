// sub_1F4E0  @0x1F4E0-0x1F656
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1F4E0(int a1, char a2, int a3)
{
  int result; // eax
  char v4[8]; // [esp+0h] [ebp-20h] BYREF
  unsigned __int8 *v5; // [esp+8h] [ebp-18h]
  int v6; // [esp+Ch] [ebp-14h]
  int v7; // [esp+10h] [ebp-10h]
  int i; // [esp+14h] [ebp-Ch]
  unsigned int v9; // [esp+18h] [ebp-8h]
  int v10; // [esp+1Ch] [ebp-4h]

  strcpy(v4, "    ");
  v9 = 3;
  v10 = 0;
  v5 = (unsigned __int8 *)sub_2CFA0(a1: a3);
  v6 = *v5;
  v7 = v5[1];
  result = dword_69CE4 / 24 - 1;
  if ( result < v6 )
  {
    result = dword_69CE4 / 24 + 13;
    if ( result > v6 )
    {
      result = dword_69CE0 / 24 - 1;
      if ( result <= v7 )
      {
        result = dword_69CE0 / 24 + 8;
        if ( result >= v7 )
        {
          result = sprintf(a1: v4, a2: "%d", a1);
          for ( i = 0; i < 4; ++i )
          {
            byte_64120[i + dword_64378] = 6 * i + 2;
            byte_641E8[i + dword_64378] = a3;
            if ( strlen(a1: v4) <= v9 )
              byte_642B0[i + dword_64378] = -1;
            else
              byte_642B0[i + dword_64378] = v4[v10++] + a2 - 48;
            --v9;
            result = i;
          }
          dword_64378 += 4;
        }
      }
    }
  }
  return result;
}
