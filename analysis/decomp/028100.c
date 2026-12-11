// sub_28100  @0x28100-0x28275
// Hex-Rays decompilation, verbatim.
int __cdecl sub_28100(int a1, int a2, int a3, int *a4, int *a5)
{
  _BYTE v6[40]; // [esp+0h] [ebp-44h] BYREF
  int v7; // [esp+28h] [ebp-1Ch]
  int v8; // [esp+2Ch] [ebp-18h]
  int v9; // [esp+30h] [ebp-14h]
  int v10; // [esp+34h] [ebp-10h]
  int v11; // [esp+38h] [ebp-Ch]
  int v12; // [esp+3Ch] [ebp-8h]

  v8 = sub_27810(a1, a2: (int)v6);
  v11 = sub_2CFA0(a1);
  v9 = *(unsigned __int8 *)(v11 + 2);
  do
  {
    while ( 1 )
    {
      while ( 1 )
      {
        while ( 1 )
        {
          sub_2F080(a1: a3, a2: 151, a3: a2 + 15192, a4: 320, a5: 151, a6: 149);
          sub_276C0(a1, a2: *a4, a3: *a5, a4: a2 + 15192, a5: 320);
          v7 = sub_278B0(a1: a2, a2: a3, a3: a1, a4: *a4, a5: *a5);
          if ( v7 != 72 )
            break;
          if ( *a5 != 0 && *a4 > --*a5 )
            *a4 = *a5;
        }
        if ( v7 != 80 )
          break;
        if ( v8 - 1 > *a5 && *a4 + 8 <= ++*a5 )
          *a4 = *a5 - 7;
      }
      if ( v7 != 28 && v7 != 57 )
        break;
      v12 = sub_18BC0(a1: (unsigned __int8)v6[*a5]);
      v10 = *(unsigned __int8 *)(v12 + 5);
      if ( *(__int16 *)(v11 + 68) >= v10 )
        return 1;
    }
  }
  while ( v7 != 1 && v7 != 83 );
  return -1;
}
