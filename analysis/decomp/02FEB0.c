// sub_2FEB0  @0x2FEB0-0x2FFBC
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2FEB0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10)
{
  int result; // eax
  int i; // [esp+0h] [ebp-1Ch]
  int j; // [esp+4h] [ebp-18h]
  int v13; // [esp+8h] [ebp-14h]
  int v14; // [esp+Ch] [ebp-10h]
  int v15; // [esp+10h] [ebp-Ch]
  int v16; // [esp+14h] [ebp-8h]
  int v17; // [esp+18h] [ebp-4h]

  if ( a10 > 8 )
  {
    v13 = 2304;
    v14 = 0;
    a10 = 16 - a10;
  }
  else
  {
    v13 = 0;
    v14 = 2304;
  }
  v17 = (a10 << 10) + a7;
  v15 = *(_DWORD *)(v17 + 4 * (v13 + a9));
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= a6 )
      break;
    for ( j = 0; j < a5; ++j )
    {
      if ( *(_BYTE *)(j + a1) != 0 )
      {
        v16 = ((*(_DWORD *)(v17 + 4 * (v14 + *(unsigned __int8 *)(j + a1))) + v15) >> 4) & 0xF0F0F;
        *(_BYTE *)(j + a3) = *(_BYTE *)(((v16 >> 12) | (unsigned __int16)v16) + a8);
      }
    }
    a1 += a2;
    a3 += a4;
  }
  return result;
}
