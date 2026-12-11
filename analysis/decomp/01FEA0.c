// sub_1FEA0  @0x1FEA0-0x1FF26
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1FEA0(int a1, int a2, char *a3, char a4)
{
  int result; // eax
  char *v5; // edx
  int j; // [esp+0h] [ebp-Ch]
  int i; // [esp+4h] [ebp-8h]
  char v8; // [esp+8h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = (unsigned __int8)byte_6403D;
    if ( (unsigned __int8)byte_6403D <= i )
      break;
    for ( j = 0; (unsigned __int8)byte_6403C > j; ++j )
    {
      if ( (j & 7) != 0 )
      {
        v8 *= 2;
      }
      else
      {
        v5 = a3++;
        v8 = *v5;
      }
      if ( v8 < 0 )
        *(_BYTE *)(j + a1) = a4;
    }
    a1 += a2;
  }
  return result;
}
