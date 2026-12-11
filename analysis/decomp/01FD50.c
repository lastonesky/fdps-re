// sub_1FD50  @0x1FD50-0x1FE91
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1FD50(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int result; // eax
  int j; // [esp+0h] [ebp-Ch]
  int i; // [esp+4h] [ebp-8h]
  int v10; // [esp+8h] [ebp-4h]
  int v11; // [esp+28h] [ebp+1Ch]

  result = dword_64046 * a4;
  v11 = dword_64046 * a4 + a3;
  if ( a6 != 0 )
  {
    v10 = a1;
    for ( i = 0; ; ++i )
    {
      result = (unsigned __int8)byte_6403D;
      if ( (unsigned __int8)byte_6403D <= i )
        break;
      for ( j = 0; (unsigned __int8)byte_6403C > j; ++j )
        *(_BYTE *)(j + v10) = a6;
      v10 += a2;
    }
  }
  if ( byte_6404A != 0 )
  {
    sub_1FEA0(a1: a2 + a1, a2, a3: v11, a4: a7);
    sub_1FEA0(a1: a1 - 1, a2, a3: v11, a4: a7);
    sub_1FEA0(a1: a1 - a2, a2, a3: v11, a4: a7);
    result = sub_1FEA0(a1: a1 + 1, a2, a3: v11, a4: a7);
  }
  else if ( a7 != 0 )
  {
    result = sub_1FEA0(a1: a1 + a2 * dword_64042 + dword_6403E, a2, a3: v11, a4: a7);
  }
  if ( a5 != 0 )
    return sub_1FEA0(a1, a2, a3: v11, a4: a5);
  return result;
}
