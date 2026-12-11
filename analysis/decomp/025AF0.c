// sub_25AF0  @0x25AF0-0x25C89
// Hex-Rays decompilation, verbatim.
int __cdecl sub_25AF0(int a1, int a2, int a3, int a4, unsigned int *a5)
{
  int v6; // [esp+0h] [ebp-20h]
  int v7; // [esp+4h] [ebp-1Ch]
  int i; // [esp+8h] [ebp-18h]
  int v9; // [esp+10h] [ebp-10h]
  int v10; // [esp+14h] [ebp-Ch]

  v7 = 0;
  v10 = sub_2CFA0(a1);
  v9 = *(unsigned __int8 *)(v10 + 2);
  for ( i = 0; i < 8; ++i )
  {
    if ( (*(_BYTE *)(v10 + 2 * i + 10) & 0x80) == 0 )
      ++v7;
  }
  do
  {
    while ( 1 )
    {
      while ( 1 )
      {
        while ( 1 )
        {
          sub_2F080(a1: a4, a2: 151, a3: a3 + 15192, a4: 320, a5: 151, a6: 149);
          sub_24E70(a1, a2: *a5, a3: a3 + 15192, a4: 320);
          v6 = sub_170B0(a1: a3, a2: a3, a3: v9, a4: 0);
          if ( v6 != 72 )
            break;
          sub_2A1C0(a1: aBeepWav_0);
          if ( *a5 != 0 )
            --*a5;
          else
            *a5 = v7 - 1;
        }
        if ( v6 != 80 )
          break;
        sub_2A1C0(a1: aBeepWav_0);
        if ( v7 - 1 == *a5 )
          *a5 = 0;
        else
          ++*a5;
      }
      if ( v6 != 28 && v6 != 57 )
        break;
      if ( a2 == 0 )
        return 1;
      if ( *(_BYTE *)(sub_18B30(a1: *(unsigned __int8 *)(v10 + 2 * *a5 + 11)) + 13) != 0 )
        return 1;
    }
  }
  while ( v6 != 1 && v6 != 83 );
  return -1;
}
