// sub_2AF40  @0x2AF40-0x2B00A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2AF40(int a1, int a2, int a3, unsigned __int8 *a4)
{
  int i; // [esp+0h] [ebp-24h]
  int v6; // [esp+4h] [ebp-20h]
  int v7; // [esp+8h] [ebp-1Ch]
  int v8; // [esp+10h] [ebp-14h]
  int v9; // [esp+14h] [ebp-10h]
  int v10; // [esp+18h] [ebp-Ch]
  unsigned __int8 *v12; // [esp+1Ch] [ebp-8h]

  v6 = 10000000;
  v7 = 256;
  for ( i = 0; i < 256; ++i )
  {
    v8 = a1 - *a4;
    v12 = a4 + 1;
    v9 = a2 - *v12++;
    v10 = a3 - *v12;
    a4 = v12 + 1;
    if ( v10 * v10 + v9 * v9 + v8 * v8 < v6 )
    {
      v6 = v10 * v10 + v9 * v9 + v8 * v8;
      v7 = i;
    }
  }
  return v7;
}
