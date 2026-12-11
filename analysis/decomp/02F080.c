// sub_2F080  @0x2F080-0x2F11D
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2F080(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int result; // eax
  int j; // [esp+0h] [ebp-10h]
  int i; // [esp+0h] [ebp-10h]
  int v9; // [esp+8h] [ebp-8h]

  v9 = a1;
  if ( a2 != 0 )
  {
    for ( i = 0; ; ++i )
    {
      result = i;
      if ( i >= a6 )
        break;
      memmove(a1: a3, a2: v9, a3: a5);
      v9 += a2;
      a3 += a4;
    }
  }
  else
  {
    for ( j = 0; ; ++j )
    {
      result = j;
      if ( j >= a6 )
        break;
      memset(a1: a3, a2: a1, a3: a5);
      a3 += a4;
    }
  }
  return result;
}
